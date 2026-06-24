/**
 * @file ds18b20.h
 * @author Rui Azevedo (ruihfazevedo@gmail.com)
 * @brief DS18B20 1-Wire temperature sensor — HAPI component.
 */

#pragma once
#include <hapi/hapi.h>
#include <stdint.h>

namespace oneSensor {

  // DS18B20 — Maxim/Dallas 1-Wire temperature sensor, 9–12-bit resolution.
  //
  // Protocol (single device on bus, Skip ROM):
  //   1. reset → skip ROM → convert (0x44) — starts 750ms conversion
  //   2. reset → skip ROM → read scratchpad (0xBE) — 9 bytes; bytes 0-1 = temp
  //
  // Temperature: 16-bit signed, LSB = 1/16 °C.
  //   Byte0 = LSB, Byte1 = MSB. Example: 0x01A2 → 26.125 °C
  //
  // OneWireBus must provide: begin(), reset() → bool, skip(), writeByte(u8), readByte() → u8.
  // Compatible with oneBus::OneWire<PinN> (Arduino) or any OneWireMaster<Core> chain.
  //
  // Non-blocking use:
  //   DS18B20<Bus>::trigger();         // send convert command
  //   delay(750);                      // wait for conversion
  //   auto r = DS18B20<Bus>::read();   // read result
  //
  // Blocking use:
  //   auto r = DS18B20<Bus>::sample(); // trigger + 750ms wait + read
  /// @brief DS18B20 1-Wire temperature sensor; sample() returns Reading with tempC()
  template<typename OneWireBus>
  struct DS18B20 {
    struct SensorDef { SensorDef() = delete; };
    using Api = hapi::APIOf<SensorDef, DS18B20<OneWireBus>>;

    struct Reading {
      int16_t raw;   // signed 16-bit, 1/16 °C per LSB
      bool    ok;    // false if no device present on reset

      float   tempC()  const { return raw / 16.0f; }
      int16_t tempX16()const { return raw; }  // fixed-point access (no float)
    };

    template<typename O>
    struct Part : O {
      static void begin() { OneWireBus::begin(); O::begin(); }

      // Send convert command; caller must wait ≥750ms before read().
      static bool trigger() {
        if (!OneWireBus::reset()) return false;
        OneWireBus::skip();
        OneWireBus::writeByte(0x44);  // Convert T
        return true;
      }

      // Read scratchpad after conversion is complete.
      static Reading read() {
        if (!OneWireBus::reset()) return { 0, false };
        OneWireBus::skip();
        OneWireBus::writeByte(0xBE);  // Read Scratchpad
        uint8_t lo = OneWireBus::readByte();
        uint8_t hi = OneWireBus::readByte();
        // Discard remaining 7 bytes
        for (uint8_t i = 2; i < 9; ++i) OneWireBus::readByte();
        return { int16_t(uint16_t(hi) << 8 | lo), true };
      }

      // Blocking: trigger + wait + read (~750ms).
      static Reading sample() {
        if (!trigger()) return { 0, false };
#ifdef ARDUINO
        ::delay(750);
#else
        // Provide ST7735_DELAY_MS-style override if needed on non-Arduino
        for (volatile uint32_t i = 0; i < 750000UL; ++i);
#endif
        return read();
      }
    };
  };

} // oneSensor
