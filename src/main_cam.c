#include "esp_camera.h"
#include "DFRobotDFPlayerMini.h"
#include "HardwareSerial.h"

// ================= CAMERA PINS =================

#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     0
#define SIOD_GPIO_NUM    26
#define SIOC_GPIO_NUM   27

#define Y9_GPIO_NUM     35
#define Y8_GPIO_NUM     34
#define Y7_GPIO_NUM     39
#define Y6_GPIO_NUM     36
#define Y5_GPIO_NUM     21
#define Y4_GPIO_NUM     19
#define Y3_GPIO_NUM     18
#define Y2_GPIO_NUM      5

#define VSYNC_GPIO_NUM  25
#define HREF_GPIO_NUM  23
#define PCLK_GPIO_NUM  22

// ================= DFPLAYER =================

#define DF_RX_PIN 13
#define DF_TX_PIN 14

HardwareSerial dfSerial(1);
DFRobotDFPlayerMini player;

// ================= ROBOT SIGNAL =================

#define ROBOT_ENABLE_PIN 15

// ================= DETECTION SETTINGS =================

#define DARK_THRESHOLD 80

// These are provisional values.
// They MUST be calibrated with your actual tray.

#define THRESHOLD_1  8.0
#define THRESHOLD_2  15.0
#define THRESHOLD_3  22.0

// ================= VARIABLES =================

int detectedCount = -1;
int previousCount = -1;

bool robotStarted = false;

unsigned long lastDetectionTime = 0;

const unsigned long DETECTION_INTERVAL = 2000;

// ================= CAMERA INITIALIZATION =================

void startCamera() {

  camera_config_t config;

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;

  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;

  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;

  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  config.xclk_freq_hz = 20000000;

  config.pixel_format = PIXFORMAT_GRAYSCALE;

  config.frame_size = FRAMESIZE_QQVGA;

  config.jpeg_quality = 12;

  config.fb_count = 1;

  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

  config.fb_location = CAMERA_FB_IN_DRAM;

  esp_err_t result = esp_camera_init(&config);

  if (result != ESP_OK) {

    Serial.println("Camera initialization failed!");

    while (true) {
      delay(1000);
    }

  }

  Serial.println("Camera initialized successfully!");
}

// ================= IMAGE DETECTION =================

float calculateDarkPercentage(camera_fb_t *frame) {

  if (!frame) return 0;

  int darkPixels = 0;

  int totalPixels = frame->width * frame->height;

  for (int i = 0; i < totalPixels; i++) {

    if (frame->buf[i] < DARK_THRESHOLD) {
      darkPixels++;
    }

  }

  float percentage = (darkPixels * 100.0) / totalPixels;

  return percentage;
}

// ================= COUNT ESTIMATION =================

int estimateCount(float darkPercentage) {

  Serial.print("Dark pixel percentage: ");
  Serial.println(darkPercentage);

  if (darkPercentage < THRESHOLD_1) {
    return 0;
  }

  else if (darkPercentage < THRESHOLD_2) {
    return 1;
  }

  else if (darkPercentage < THRESHOLD_3) {
    return 2;
  }

  else {
    return 3;
  }
}

// ================= AUDIO =================

void playAudio(int track) {

  Serial.print("Playing audio track: ");
  Serial.println(track);

  player.playMp3Folder(track);
}

// ================= SETUP =================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("===== LAST-BITE STARTING =====");

  // Keep robot disabled initially
  pinMode(ROBOT_ENABLE_PIN, OUTPUT);
  digitalWrite(ROBOT_ENABLE_PIN, LOW);

  // Initialize camera
  startCamera();

  // Initialize DFPlayer
  dfSerial.begin(9600, SERIAL_8N1, DF_RX_PIN, DF_TX_PIN);

  if (player.begin(dfSerial)) {

    Serial.println("DFPlayer connected!");

    player.volume(25);

  }

  else {

    Serial.println("DFPlayer not detected!");

  }

  delay(2000);

  Serial.println("System ready!");

}

// ================= LOOP =================

void loop() {

  if (robotStarted) {
    delay(100);
    return;
  }

  if (millis() - lastDetectionTime < DETECTION_INTERVAL) {
    return;
  }

  lastDetectionTime = millis();

  // Capture image
  camera_fb_t *frame = esp_camera_fb_get();

  if (!frame) {

    Serial.println("Camera capture failed!");

    return;
  }

  // Calculate dark pixels
  float darkPercentage = calculateDarkPercentage(frame);

  // Estimate number of chocolates
  detectedCount = estimateCount(darkPercentage);

  Serial.print("Detected toffees: ");
  Serial.println(detectedCount);

  // Release camera memory
  esp_camera_fb_return(frame);

  // Only respond when the count changes
  if (detectedCount != previousCount) {

    previousCount = detectedCount;

    if (detectedCount >= 3) {

      playAudio(1);

    }

    else if (detectedCount == 2) {

      playAudio(2);

    }

    else if (detectedCount == 1) {

      playAudio(3);

      delay(5000);

      Serial.println("ONE TOFFEE LEFT!");
      Serial.println("ROBOT ACTIVATING!");

      playAudio(4);

      digitalWrite(ROBOT_ENABLE_PIN, HIGH);

      robotStarted = true;

    }

    else if (detectedCount == 0) {

      Serial.println("Tray empty!");

    }

  }

}
