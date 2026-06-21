# OneSensor

HAPI sensor driver components — parameterized on bus from [OneBus](https://github.com/neu-rah/OneBus) and chip from [OneChip](https://github.com/InternetOfPins/OneChip). Zero dynamic allocation, pure-static dispatch.

## Drivers

### DS18B20 — 1-Wire temperature sensor

```cpp
#include <oneSensor/temperature/ds18b20.h>
```

### MPU6050 — I2C IMU (accelerometer + gyroscope)

```cpp
#include <oneSensor/imu/mpu6050.h>
```

## Usage

Sensors compose with HAPI chains. The bus and chip parameters select the hardware backend at compile time — no virtual dispatch.

```cpp
#include <oneSensor/oneSensor.h>
```

## Dependencies

- [HAPI](https://github.com/InternetOfPins/HAPI)
- [OneChip](https://github.com/InternetOfPins/OneChip)
- [OneBus](https://github.com/neu-rah/OneBus)
