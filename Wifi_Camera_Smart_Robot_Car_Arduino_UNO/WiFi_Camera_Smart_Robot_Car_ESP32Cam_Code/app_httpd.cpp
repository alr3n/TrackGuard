// app_httpd.cpp
// ESP32-CAM HTTP Server — URLs matched exactly to WiFi_Camera_Smart_Robot_Car.apk
//
// App sends these HTTP GET requests:
//   http://192.168.4.1:80/state?cmd=F   → Forward
//   http://192.168.4.1:80/state?cmd=B   → Backward
//   http://192.168.4.1:80/state?cmd=L   → Left
//   http://192.168.4.1:80/state?cmd=R   → Right
//   http://192.168.4.1:80/state?cmd=S   → Stop
//   http://192.168.4.1:80/state?cmd=H   → Servo Up
//   http://192.168.4.1:80/state?cmd=G   → Servo Down
//   http://192.168.4.1:80/state?cmd=A   → Obstacle Avoidance
//   http://192.168.4.1:80/state?cmd=Z   → Follow Mode
//   http://192.168.4.1:80/state?cmd=T   → Line Tracing
//   http://192.168.4.1:80/state?cmd=W   → LED On
//   http://192.168.4.1:80/state?cmd=w   → LED Off
//   http://192.168.4.1:80/control?var=quality&val=X → JPEG quality
//   http://192.168.4.1:80/capture       → Single JPEG snapshot
//   http://192.168.4.1:81/stream        → MJPEG live stream

#include "esp_http_server.h"
#include "esp_camera.h"
#include "esp_timer.h"
#include "img_converters.h"
#include "Arduino.h"
#include "camera_index.h"

// ── MJPEG boundary ───────────────────────────────────────────────────────────
#define PART_BOUNDARY "123456789000000000000987654321"
static const char *_STREAM_CONTENT_TYPE =
    "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;
static const char *_STREAM_BOUNDARY = "\r\n--" PART_BOUNDARY "\r\n";
static const char *_STREAM_PART =
    "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

static httpd_handle_t camera_httpd = NULL;
static httpd_handle_t stream_httpd = NULL;

// External LED pin (defined in .ino)
extern int flsh_lamp;
extern int ledVal;

// ── Forward command to Arduino UNO via Serial2 ───────────────────────────────
static void sendCommand(char cmd) {
  char buf[4];
  snprintf(buf, sizeof(buf), "%%%c#", cmd);
  Serial2.print(buf);
  Serial.printf("[CMD] → Arduino: %s\n", buf);
}

// ── Index page  (GET /) ──────────────────────────────────────────────────────
static esp_err_t index_handler(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html");
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  return httpd_resp_send(req, index_html, index_html_len);
}

// ── Capture  (GET /capture) ──────────────────────────────────────────────────
static esp_err_t capture_handler(httpd_req_t *req) {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) { httpd_resp_send_500(req); return ESP_FAIL; }
  httpd_resp_set_type(req, "image/jpeg");
  httpd_resp_set_hdr(req, "Content-Disposition", "inline; filename=capture.jpg");
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  esp_err_t res = httpd_resp_send(req, (const char *)fb->buf, fb->len);
  esp_camera_fb_return(fb);
  return res;
}

// ── State / motor control  (GET /state?cmd=X) ────────────────────────────────
static esp_err_t state_handler(httpd_req_t *req) {
  char query[32] = {0};
  char cmd_val[4] = {0};

  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");

  if (httpd_req_get_url_query_str(req, query, sizeof(query)) == ESP_OK) {
    if (httpd_query_key_value(query, "cmd", cmd_val, sizeof(cmd_val)) == ESP_OK) {
      char cmd = cmd_val[0];
      Serial.printf("[APP] Received cmd: %c\n", cmd);

      // Handle LED commands directly on ESP32
      if (cmd == 'W') {
        ledcWrite(7, ledVal);   // flash LED on
        Serial.println("[LED] ON");
        httpd_resp_send(req, "OK", 2);
        return ESP_OK;
      }
      if (cmd == 'w') {
        ledcWrite(7, 0);        // flash LED off
        Serial.println("[LED] OFF");
        httpd_resp_send(req, "OK", 2);
        return ESP_OK;
      }

      // Forward motor commands to Arduino UNO via Serial2
      // Valid: F B L R S H G A Z T
      const char valid[] = "FBLRSHGAZTMfblrshgaztm";
      for (int i = 0; valid[i]; i++) {
        if (cmd == valid[i]) {
          if (cmd >= 'a' && cmd <= 'z') cmd -= 32; // uppercase
          sendCommand(cmd);
          httpd_resp_send(req, "OK", 2);
          return ESP_OK;
        }
      }
    }
  }
  httpd_resp_send_404(req);
  return ESP_FAIL;
}

// ── Camera quality control  (GET /control?var=quality&val=X) ─────────────────
static esp_err_t control_handler(httpd_req_t *req) {
  char query[64] = {0};
  char var_val[16] = {0};
  char val_val[8] = {0};

  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");

  if (httpd_req_get_url_query_str(req, query, sizeof(query)) == ESP_OK) {
    httpd_query_key_value(query, "var", var_val, sizeof(var_val));
    httpd_query_key_value(query, "val", val_val, sizeof(val_val));

    if (strcmp(var_val, "quality") == 0) {
      int val = atoi(val_val);
      sensor_t *s = esp_camera_sensor_get();
      if (s) {
        s->set_quality(s, val);
        Serial.printf("[CAM] Quality set to %d\n", val);
      }
    }
  }
  httpd_resp_send(req, "OK", 2);
  return ESP_OK;
}

// ── MJPEG stream  (GET /stream) ──────────────────────────────────────────────
static esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t *fb  = NULL;
  esp_err_t    res = ESP_OK;
  char         part_hdr[64];

  res = httpd_resp_set_type(req, _STREAM_CONTENT_TYPE);
  if (res != ESP_OK) return res;
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  Serial.println("[CAM] Stream client connected");

  while (true) {
    fb = esp_camera_fb_get();
    if (!fb) { res = ESP_FAIL; }
    if (res == ESP_OK)
      res = httpd_resp_send_chunk(req, _STREAM_BOUNDARY, strlen(_STREAM_BOUNDARY));
    if (res == ESP_OK) {
      size_t hlen = snprintf(part_hdr, sizeof(part_hdr), _STREAM_PART, fb->len);
      res = httpd_resp_send_chunk(req, part_hdr, hlen);
    }
    if (res == ESP_OK)
      res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);
    if (fb) { esp_camera_fb_return(fb); fb = NULL; }
    if (res != ESP_OK) { Serial.println("[CAM] Stream disconnected"); break; }
  }
  return res;
}

// ── Start both servers ───────────────────────────────────────────────────────
void startCameraServer() {
  // Port 80: all control endpoints
  {
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    cfg.server_port      = 80;
    cfg.ctrl_port        = 32768;
    cfg.max_uri_handlers = 10;
    cfg.max_open_sockets = 5;
    cfg.stack_size       = 8192;

    httpd_uri_t uris[] = {
      { "/",        HTTP_GET, index_handler,   NULL },
      { "/capture", HTTP_GET, capture_handler, NULL },
      { "/state",   HTTP_GET, state_handler,   NULL },
      { "/control", HTTP_GET, control_handler, NULL },
    };

    if (httpd_start(&camera_httpd, &cfg) == ESP_OK) {
      for (auto &u : uris) httpd_register_uri_handler(camera_httpd, &u);
      Serial.println("[HTTP] Server on port 80 — /state /control /capture");
    }
  }

  // Port 81: MJPEG stream
  {
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    cfg.server_port      = 81;
    cfg.ctrl_port        = 32769;
    cfg.max_uri_handlers = 4;
    cfg.max_open_sockets = 3;
    cfg.stack_size       = 8192;

    httpd_uri_t stream_uri = { "/stream", HTTP_GET, stream_handler, NULL };

    if (httpd_start(&stream_httpd, &cfg) == ESP_OK) {
      httpd_register_uri_handler(stream_httpd, &stream_uri);
      Serial.println("[HTTP] Stream on port 81 — /stream");
    }
  }
}
