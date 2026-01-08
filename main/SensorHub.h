#ifndef SENSOR_HUB_H
#define SENSOR_HUB_H

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h> 
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <Adafruit_HMC5883_U.h>
#include <Adafruit_BMP085.h>
#include <Adafruit_BME680.h>
#include <TinyGPSPlus.h>

class SensorHub {
public:
    SensorHub();
    void begin();
    void update();

    void pollGPS();

    void printGPS();

    float accX, accY, accZ;
    float magX, magY, magZ;
    float bmpTemp, bmpPressure;

    float temperature, humidity, pressure, gasKOhm;
    float gyroX, gyroY, gyroZ;

    int uvValue;
    int redValue, noxValue;
    float gasVoltageRED, gasVoltageNOx;

    double gpsLat, gpsLng, gpsAlt;
    int gpsSat;
    float gpsSpeedKmph;
    float gpsHdop;
    bool gpsFix;

private:
    static const uint32_t GPS_BAUD = 9600;

    // Pins
    int pinRED;
    int pinNOx;
    int pinHeater;
    int uvPin;

    // Sensor objects
    Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);
    Adafruit_HMC5883_Unified mag = Adafruit_HMC5883_Unified(12346);
    Adafruit_BMP085 bmp180;
    Adafruit_BME680 bme680;

    TinyGPSPlus gps;

    void readADXL345();
    void readHMC5883();
    void readBMP180();
    void readBME680();
    void readL3G4200D();
    void readUV();
    void readGas();
    void readGPS();
};

#endif
