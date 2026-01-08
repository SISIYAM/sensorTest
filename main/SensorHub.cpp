#include "SensorHub.h"

SensorHub::SensorHub() :
    accel(12345),
    mag(12346),
    bme680(10)
{
    accX = accY = accZ = 0;

    gpsLat = gpsLng = gpsAlt = 0;
    gpsSat = 0;
    gpsSpeedKmph = 0;
    gpsHdop = 99.99f;
    gpsFix = false;

    // Gas sensor pins
    pinRED = A0;
    pinNOx = A1;
    pinHeater = 8;

    // UV sensor pin
    uvPin = A2;
}

void SensorHub::begin() {
    Serial.println("===== SENSOR INITIALIZATION =====");

    Wire.begin();
    SPI.begin();

    // ---- ADXL345 ----
    Serial.print("ADXL345 Accelerometer: ");
    if (!accel.begin()) {
        Serial.println("❌ NOT FOUND!");
    } else {
        Serial.println("✔ FOUND");
    }

    // ---- HMC5883 Compass ----
    Serial.print("HMC5883 Magnetometer: ");
    if (!mag.begin()) {
        Serial.println("❌ NOT FOUND!");
    } else {
        Serial.println("✔ FOUND");
    }

    // ---- BMP180 ----
    Serial.print("BMP180 Pressure Sensor: ");
    if (!bmp180.begin()) {
        Serial.println("❌ NOT FOUND!");
    } else {
        Serial.println("✔ FOUND");
    }

     // ---- BME680 ----
    Serial.print("BME680 Gas/Temp/Humidity (SPI): ");

    if (!bme680.begin()) {
        Serial.println("❌ BME680 NOT FOUND! Check SPI wiring (SCK/MISO/MOSI/CS).");
    } else {
        Serial.println("✔ BME680 FOUND!");

        bme680.setTemperatureOversampling(BME680_OS_8X);
        bme680.setHumidityOversampling(BME680_OS_2X);
        bme680.setPressureOversampling(BME680_OS_4X);
        bme680.setIIRFilterSize(BME680_FILTER_SIZE_3);
        bme680.setGasHeater(320, 150);
    }

    // ---- L3G4200D GYRO ----
    Serial.print("L3G4200D Gyroscope: ");
    Wire.beginTransmission(0x69);
    if (Wire.endTransmission() != 0) {
        Serial.println("❌ NOT FOUND!");
    } else {
        Serial.println("✔ FOUND");
    }

    // ---- GPS MODULE ----
    Serial.print("GPS Module: ");
    Serial1.begin(GPS_BAUD);
    delay(500);

    if (Serial1.available()) {
        Serial.println("✔ FOUND (Serial Active)");
    } else {
        Serial.println("⚠ NO DATA YET (Maybe Indoor)");
    }

    // GAS SENSOR HEATER
    pinMode(pinHeater, OUTPUT);
    digitalWrite(pinHeater, HIGH);

    Serial.println("===== SENSOR INIT COMPLETE =====");
}


void SensorHub::update() {
    readADXL345();
    readHMC5883();
    readBMP180();
    readBME680();
    readL3G4200D();
    readUV();
    readGas();
}

void SensorHub::pollGPS() {
    readGPS();
}

/* ============================================================
                INDIVIDUAL SENSOR READ FUNCTIONS
   ============================================================ */

void SensorHub::readADXL345() {
    sensors_event_t e;
    accel.getEvent(&e);
    accX = e.acceleration.x;
    accY = e.acceleration.y;
    accZ = e.acceleration.z;
}

void SensorHub::readHMC5883() {
    sensors_event_t e;
    mag.getEvent(&e);
    magX = e.magnetic.x;
    magY = e.magnetic.y;
    magZ = e.magnetic.z;
}

void SensorHub::readBMP180() {
    bmpTemp = bmp180.readTemperature();
    bmpPressure = bmp180.readPressure();
}

void SensorHub::readBME680() {
    if (!bme680.performReading()) {
        Serial.println("⚠ BME680 Read Failed");
        return;
    }
    temperature = bme680.temperature;
    humidity = bme680.humidity;
    pressure = bme680.pressure / 100.0;
    gasKOhm = bme680.gas_resistance / 1000.0;
}


void SensorHub::readL3G4200D() {
    Wire.beginTransmission(0x69);
    Wire.write(0x28 | 0x80); 
    Wire.endTransmission();
    Wire.requestFrom(0x69, 6);

    gyroX = (Wire.read() | (Wire.read() << 8));
    gyroY = (Wire.read() | (Wire.read() << 8));
    gyroZ = (Wire.read() | (Wire.read() << 8));
}


void SensorHub::readUV() {
    uvValue = analogRead(uvPin);
}


void SensorHub::readGas() {
    redValue = analogRead(pinRED);   // A0
    noxValue = analogRead(pinNOx);   // A1

    // Convert ADC to volts
    gasVoltageRED = redValue * (5.0 / 1023.0);
    gasVoltageNOx = noxValue * (5.0 / 1023.0);
}

/* ---- GPS ---- */
void SensorHub::readGPS() {
    while (Serial1.available()) {
        gps.encode(Serial1.read());
    }

    gpsFix = gps.location.isValid() && gps.location.age() < 2000;

    if (gpsFix) {
        gpsLat = gps.location.lat();
        gpsLng = gps.location.lng();
    }

    if (gps.altitude.isValid()) {
        gpsAlt = gps.altitude.meters();
    }

    if (gps.speed.isValid()) {
        gpsSpeedKmph = gps.speed.kmph();
    }

    gpsSat = gps.satellites.isValid() ? gps.satellites.value() : 0;
    gpsHdop = gps.hdop.isValid() ? gps.hdop.hdop() : 99.99f;
}

void SensorHub::printGPS() {
    bool fix = gps.location.isValid() && gps.location.age() < 2000;

    if (fix) {
        Serial.println("----- GPS FIX OK -----");

        Serial.print("Latitude  : ");
        Serial.println(gps.location.lat(), 6);

        Serial.print("Longitude : ");
        Serial.println(gps.location.lng(), 6);

        Serial.print("Altitude  : ");
        Serial.print(gps.altitude.meters());
        Serial.println(" m");

        Serial.print("Speed     : ");
        Serial.print(gps.speed.kmph());
        Serial.println(" km/h");

        Serial.print("Satellites: ");
        Serial.println(gps.satellites.value());

        Serial.print("HDOP      : ");
        Serial.println(gps.hdop.hdop());

        Serial.print("Time (UTC): ");
        if (gps.time.isValid()) {
            char t[16];
            sprintf(t, "%02d:%02d:%02d",
                    gps.time.hour(),
                    gps.time.minute(),
                    gps.time.second());
            Serial.println(t);
        } else {
            Serial.println("N/A");
        }

    } else {
        Serial.println("----- NO GPS FIX -----");

        Serial.print("Satellites: ");
        Serial.println(gps.satellites.isValid() ? gps.satellites.value() : 0);

        Serial.print("HDOP      : ");
        Serial.println(gps.hdop.isValid() ? gps.hdop.hdop() : 99.99);
    }

    Serial.println();
}
