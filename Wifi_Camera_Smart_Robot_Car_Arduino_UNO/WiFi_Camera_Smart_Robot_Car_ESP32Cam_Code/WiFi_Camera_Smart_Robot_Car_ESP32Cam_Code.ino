#include "esp_camera.h"
#include <WiFi.h>

/* Wifi Credentials (not used - running in AP mode) */
String sta_ssid = "iQOO";
String sta_password = "12345678";

#define RXD2 15
#define TXD2 13

/* CAMERA_MODEL_AI_THINKER */
#define PWDN_GPIO_NUM  32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM   0
#define SIOD_GPIO_NUM  26
#define SIOC_GPIO_NUM  27
#define Y9_GPIO_NUM    35
#define Y8_GPIO_NUM    34
#define Y7_GPIO_NUM    39
#define Y6_GPIO_NUM    36
#define Y5_GPIO_NUM    21
#define Y4_GPIO_NUM    19
#define Y3_GPIO_NUM    18
#define Y2_GPIO_NUM     5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM  23
#define PCLK_GPIO_NUM  22

/* LED / Flash pins */
int ledVal    = 10;
int LED1      = 33;
int flsh_lamp = 4;

unsigned long previousMillis = 0;

void startCameraServer();

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  Serial.setDebugOutput(true);
  Serial.println();
  Serial.println("*TRACKGUARD - ESP32-CAM Controller*");
  Serial.println("-------------------------------------");

  /* LED pin setup */
  pinMode(flsh_lamp, OUTPUT);
  pinMode(LED1, OUTPUT);
  digitalWrite(flsh_lamp, LOW);
  digitalWrite(LED1, HIGH);

  /* Flash LED via LEDC */
  ledcSetup(7, 5000, 8);
  ledcAttachPin(flsh_lamp, 7);
  ledcWrite(7, 0);

  /* ── STEP 1: Start WiFi AP first ────────────────────────────────────────
     WiFi always starts even if camera fails                               */
  char chip_id[15];
  snprintf(chip_id, 15, "%04X", (uint16_t)(ESP.getEfuseMac() >> 32));
  String hostname = "esp32cam-" + String(chip_id);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(hostname.c_str());
  IPAddress myIP = WiFi.softAPIP();
  Serial.println("*WiFi-AP-Mode*");
  Serial.print("AP Name : "); Serial.println(hostname);
  Serial.print("AP IP   : "); Serial.println(myIP);
  delay(2000);

  /* ── STEP 2: Power cycle OV3660 ─────────────────────────────────────── */
  Serial.println("[CAM] Power cycling OV3660...");
  pinMode(PWDN_GPIO_NUM, OUTPUT);
  digitalWrite(PWDN_GPIO_NUM, HIGH);  // power down
  delay(1000);
  digitalWrite(PWDN_GPIO_NUM, LOW);   // power up
  delay(1000);

  /* ── STEP 3: Camera config ──────────────────────────────────────────── */
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 8000000;     // slow clock — required for OV3660
  config.pixel_format = PIXFORMAT_JPEG;

  if (psramFound()) {
    config.frame_size   = FRAMESIZE_QVGA;
    config.jpeg_quality = 15;
    config.fb_count     = 1;
    Serial.println("[CAM] PSRAM found");
  } else {
    config.frame_size   = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count     = 1;
    Serial.println("[CAM] No PSRAM");
  }

  /* ── STEP 4: Initialize camera ──────────────────────────────────────── */
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("[CAM] Init failed: 0x%x — camera offline\n", err);
    Serial.println("[CAM] WiFi and controls still running normally");
    // NO return — server still starts so controls work
  } else {
    Serial.println("[CAM] Init SUCCESS! OV3660 detected.");

    /* OV3660 orientation fix */
    sensor_t *s = esp_camera_sensor_get();
    if (s != NULL) {
      s->set_framesize(s,  FRAMESIZE_CIF);
      s->set_vflip(s,      1);   // flip vertically   — fixes upside down
      s->set_hmirror(s,    0);   // no horizontal mirror
      s->set_brightness(s, 1);   // slight brightness boost
      s->set_saturation(s, -2);  // cleaner image
      Serial.println("[CAM] OV3660 orientation fixed");
    }
  }

  /* ── STEP 5: Start HTTP server ──────────────────────────────────────── */
  startCameraServer();
  Serial.print("[HTTP] Ready at http://");
  Serial.println(myIP);

  digitalWrite(LED1, LOW);  // red LED on = ready
}

void loop() {
  // camera server runs in background tasks
}
