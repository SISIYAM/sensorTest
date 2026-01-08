# ATmega2560 PRO Sensor Hub

This project integrates multiple sensors on the ATmega2560 PRO (Embed) board, including environmental, motion, and gas sensors.

---

## 📦 Sensors Used

1. **GY-801 10DOF**  
   (Contains BMP180, ADXL345, HMC5883L, L3G4200D)
2. **BME680** (SPI mode only)
3. **GUVA-S12SD UV Sensor** (Analog)
4. **MiCS-4514 Gas Sensor (CJMCU-4541 Board)**

---

## 🔌 Pin Connections

### 1. **GY-801 (10DOF, I²C)**

| Sensor Board Pin | ATmega2560 Pin                   |
| ---------------- | -------------------------------- |
| VCC              | 5V (or 3.3V depending on module) |
| GND              | GND                              |
| SDA              | 20                               |
| SCL              | 21                               |

---

### 2. **BME680 (SPI Mode)**

| BME680 Pin | ATmega2560 Pin    |
| ---------- | ----------------- |
| VCC        | 3.3V              |
| GND        | GND               |
| MOSI       | 51                |
| MISO       | 50                |
| SCLK/SCK   | 52                |
| CS         | 10 (configurable) |

---

### 3. **GUVA-S12SD UV Sensor (Analog)**

| GUVA Pin | ATmega2560 Pin |
| -------- | -------------- |
| VCC      | 5V             |
| GND      | GND            |
| SIG/AOUT | A2             |

---

### 4. **MiCS-4514 Gas Sensor (CJMCU-4541 Board)**

| MiCS-4514 Pin | ATmega2560 Pin                      |
| ------------- | ----------------------------------- |
| VCC           | 5V (or 3.3V if required)            |
| GND           | GND                                 |
| RED           | A0                                  |
| NOx           | A1                                  |
| PRE (Heater)  | D8 (digital pin for on/off control) |

---

## ⚡ Quick Pin Summary

| Sensor      | Pin |
| ----------- | --- |
| GY-801 SDA  | 20  |
| GY-801 SCL  | 21  |
| BME680 MOSI | 51  |
| BME680 MISO | 50  |
| BME680 SCLK | 52  |
| BME680 CS   | 10  |
| GUVA SIG    | A2  |
| MiCS RED    | A0  |
| MiCS NOx    | A1  |
| MiCS PRE    | D8  |

---

### 5. **NEO-6M GPS Module (UART)**

| NEO-6M GPS Pin | ATmega2560 Pin                 |
| -------------- | ------------------------------ |
| VCC            | 5V (or 3.3V if required)       |
| GND            | GND                            |
| TXD            | 19 (RX2) _(GPS TX → Mega RX1)_ |
| RXD            | 18 (TX2) _(GPS RX → Mega TX1)_ |
| PPS            | optional / unused              |

---

## OV2640 Camera Pin Connection

| Camera Pin | ATmega Pro 2560 Pin | Description        |
| ---------- | ------------------- | ------------------ |
| CS         | D10                 | Camera Chip Select |
| MOSI       | D51                 | SPI MOSI           |
| MISO       | D50                 | SPI MISO           |
| SCK        | D52                 | SPI Clock          |
| SDA        | SDA (D20)           | I2C Data           |
| SCL        | SCL (D21)           | I2C Clock          |
| VCC        | 5V                  | Power              |
| GND        | GND                 | Ground             |

---

## SD Card Pin Connection

| SD Pin | ATmega Pro 2560 Pin |
| ------ | ------------------- |
| CS     | D4                  |
| MOSI   | D51                 |
| MISO   | D50                 |
| SCK    | D52                 |
| VCC    | 5V                  |
| GND    | GND                 |

---

## GPS to ATmega Pro 2560 Pin Connection

| GPS Pin | ATmega Pro 2560 Pin | Label in Your Image |
| ------- | ------------------- | ------------------- |
| VCC     | 5V                  | 5V Output           |
| GND     | GND                 | GND                 |
| TX      | Pin 19              | RXD1 / INT2         |
| RX      | Pin 18              | TXD1 / INT3         |

## 📖 Notes

- Use **3.3V** for BME680 VCC unless the breakout allows 5V.
- Connect PRE pin of MiCS-4514 to a digital pin to control the heater via code.
- GY-801 sensors communicate via **I²C** (SDA/SCL).
- UV and Gas sensors are **analog**.

---

## 🔧 References

- [GY-801 Datasheet](https://www.dfrobot.com/wiki/index.php/GY-801)
- [BME680 Adafruit Guide](https://learn.adafruit.com/adafruit-bme680-temperature-humidity-barometric-pressure-gas)
- [MiCS-4514 Datasheet](https://www.sgxsensortech.com/content/uploads/2019/01/MiCS-4514.pdf)
- [GUVA-S12SD Datasheet](https://www.alldatasheet.com/datasheet-pdf/pdf/302192/ROHM/GUVA-S12SD.html)
