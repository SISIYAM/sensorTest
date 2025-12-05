#include "SensorHub.h"

SensorHub hub;

void setup() {
  Serial.begin(115200);
  hub.begin();

  Serial.println("== Sensor System Started ==");
}

void loop() {
  hub.update();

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

  Serial.print("GPS: ");
  Serial.print(hub.gpsLat); Serial.print(", ");
  Serial.print(hub.gpsLng);
  Serial.print(" Sats: "); Serial.println(hub.gpsSat);

  Serial.println("======================");

  delay(500);
}
