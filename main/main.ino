#define OV2640_MINI_2MP_PLUS

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <ArduCAM.h>
#include "memorysaver.h"

#include "SensorHub.h"

// NOTE: Pin 10 is already used as BME680 CS in SensorHub (bme680(10)).
// So the camera CS must be a DIFFERENT pin.
#define CAM_CS 9
#define SD_CS  4
#define BME_CS 10

ArduCAM myCAM(OV2640, CAM_CS);

int imgCount = 0;

static const uint32_t CAM_SPI_HZ = 4000000;
static const uint16_t BUF_SIZE = 256;

static inline void deselectAll() {
  digitalWrite(CAM_CS, HIGH);
  digitalWrite(SD_CS, HIGH);
  digitalWrite(BME_CS, HIGH);
}

static inline void selectSD() {
  digitalWrite(CAM_CS, HIGH);
  digitalWrite(BME_CS, HIGH);
  digitalWrite(SD_CS, LOW);
}

static inline void deselectSD() {
  digitalWrite(SD_CS, HIGH);
}

void captureAndSave();
void saveToSD();

SensorHub hub;

void setup() {
  Serial.begin(115200);
  delay(200);

  hub.begin();

  // Camera + SD share the SPI bus with BME680; ensure all CS pins are outputs.
  pinMode(CAM_CS, OUTPUT);
  pinMode(SD_CS, OUTPUT);
  pinMode(BME_CS, OUTPUT);
  deselectAll();

  Serial.println("Initializing SD card...");
  selectSD();
  bool sdOK = SD.begin(SD_CS);
  deselectSD();
  if (!sdOK) {
    Serial.println("ERROR: SD card failed!");
    while (1) {
      delay(100);
    }
  }
  Serial.println("SD card OK");

  Serial.println("Initializing camera...");
  deselectAll();

  myCAM.set_format(JPEG);
  myCAM.InitCAM();
  myCAM.OV2640_set_JPEG_size(OV2640_640x480);
  myCAM.clear_fifo_flag();

  Serial.println("Camera ready");
  Serial.println("Send 'c' to capture image");

  Serial.println("== Sensor System Started ==");
}

void loop() {
  static bool captureRequested = false;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'c' || c == 'C') {
      captureRequested = true;
    }
  }

  // Always keep GPS decoding responsive.
  hub.pollGPS();

  if (captureRequested) {
    captureRequested = false;
    captureAndSave();
  }

  // Keep all SPI devices deselected unless actively used.
  deselectAll();

  static unsigned long lastSensorUpdate = 0;
  static unsigned long lastSensorPrint = 0;
  static unsigned long lastGPSPrint = 0;

  const unsigned long SENSOR_UPDATE_MS = 200;
  const unsigned long SENSOR_PRINT_MS = 500;

  unsigned long now = millis();

  if (now - lastSensorUpdate >= SENSOR_UPDATE_MS) {
    lastSensorUpdate = now;
    hub.update();
  }

  if (now - lastSensorPrint >= SENSOR_PRINT_MS) {
    lastSensorPrint = now;

    Serial.println("=== SENSOR DATA ===");

    Serial.print("ACC: ");
    Serial.print(hub.accX); Serial.print(", ");
    Serial.print(hub.accY); Serial.print(", ");
    Serial.println(hub.accZ);

    Serial.print("MAG: ");
    Serial.print(hub.magX); Serial.print(", ");
    Serial.print(hub.magY); Serial.print(", ");
    Serial.println(hub.magZ);

    Serial.print("BMP Temp: "); Serial.println(hub.bmpTemp);
    Serial.print("BMP Press: "); Serial.println(hub.bmpPressure);

    Serial.print("BME Temp: "); Serial.println(hub.temperature);
    Serial.print("Humidity: "); Serial.println(hub.humidity);
    Serial.print("Pressure: "); Serial.println(hub.pressure);
    Serial.print("Gas: "); Serial.print(hub.gasKOhm); Serial.println(" KΩ");

    Serial.print("Gyro: ");
    Serial.print(hub.gyroX); Serial.print(", ");
    Serial.print(hub.gyroY); Serial.print(", ");
    Serial.println(hub.gyroZ);

    Serial.print("UV Raw: "); Serial.println(hub.uvValue);

    Serial.print("Gas RED Raw: "); Serial.println(hub.redValue);
    Serial.print("Gas NOX Raw: "); Serial.println(hub.noxValue);

    Serial.println("======================");
  }

  if (now - lastGPSPrint >= 1000) {
    lastGPSPrint = now;
    hub.printGPS();
  }
}

void captureAndSave() {
  Serial.println("Capturing image...");

  deselectAll();

  myCAM.flush_fifo();
  myCAM.clear_fifo_flag();
  myCAM.start_capture();

  while (!myCAM.get_bit(ARDUCHIP_TRIG, CAP_DONE_MASK)) {
    // wait
  }

  Serial.println("Capture done");
  saveToSD();
}

void saveToSD() {
  uint32_t length = myCAM.read_fifo_length();

  Serial.print("FIFO length: ");
  Serial.println(length);

  if (length == 0 || length > 2097152UL) {
    Serial.println("ERROR: Invalid image length");
    myCAM.clear_fifo_flag();
    return;
  }

  char filename[24];
  sprintf(filename, "/IMG%03d.JPG", imgCount++);

  deselectAll();
  selectSD();
  File imgFile = SD.open(filename, FILE_WRITE);
  deselectSD();

  if (!imgFile) {
    Serial.println("ERROR: File create failed");
    myCAM.clear_fifo_flag();
    return;
  }

  uint8_t buf[BUF_SIZE];
  uint32_t remaining = length;

  SPI.beginTransaction(SPISettings(CAM_SPI_HZ, MSBFIRST, SPI_MODE0));
  myCAM.CS_LOW();
  myCAM.set_fifo_burst();

  while (remaining > 0) {
    uint16_t toRead = remaining > BUF_SIZE ? BUF_SIZE : remaining;

    for (uint16_t i = 0; i < toRead; i++) {
      buf[i] = SPI.transfer(0x00);
    }

    myCAM.CS_HIGH();
    SPI.endTransaction();

    selectSD();
    imgFile.write(buf, toRead);
    deselectSD();

    SPI.beginTransaction(SPISettings(CAM_SPI_HZ, MSBFIRST, SPI_MODE0));
    myCAM.CS_LOW();
    myCAM.set_fifo_burst();

    remaining -= toRead;
  }

  myCAM.CS_HIGH();
  SPI.endTransaction();

  imgFile.close();
  myCAM.clear_fifo_flag();

  Serial.print("Saved: ");
  Serial.println(filename);
}
