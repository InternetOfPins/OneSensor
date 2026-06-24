/**
 * @file oneSensor.h
 * @author Rui Azevedo (ruihfazevedo@gmail.com)
 * @brief OneSensor — master include for all sensor drivers.
 *
 * DS18B20 requires a 1-Wire bus: include <oneBus/oneWire.h> and pass
 * oneBus::OneWire<PinN> as the Bus parameter.
 *
 * MPU6050 requires an I2C bus: include <oneBus/i2c.h> and pass
 * the assembled TwiMaster chain as the TwiMaster parameter.
 */

#pragma once
#include <oneSensor/temperature/ds18b20.h>
#include <oneSensor/imu/mpu6050.h>
