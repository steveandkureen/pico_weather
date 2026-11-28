// Outdoor station pin map: Raspberry Pi Pico 2 (RP2350A).
// Wiring table and rationale: docs/plan.md, Step 0b.
//
// The LoRa and I2C pins match base/src/board.h so the drivers are shared.
#pragma once

#include <cstdint>

namespace board {

// --- LoRa module (DX-SMART DX-LR22-900T22D, LLCC68, UART + AT commands) ----
constexpr unsigned kLoraUart = 1;      // uart1
constexpr uint32_t kLoraBaud = 9600;   // module default; may raise later
constexpr unsigned kLoraTx = 8;        // GP8  -> module RXD
constexpr unsigned kLoraRx = 9;        // GP9  <- module TXD
constexpr unsigned kLoraM0 = 10;       // GP10 -> M0 (held low; module default ignores it)
constexpr unsigned kLoraM1 = 11;       // GP11 -> M1 (held low)
constexpr unsigned kLoraAux = 12;      // GP12 <- AUX (high = busy, low = idle)
constexpr unsigned kLoraPowerEn = 13;  // GP13 -> load switch / MOSFET, high = module powered

// --- I2C sensors -------------------------------------------------------------
constexpr unsigned kI2c = 0;           // i2c0
constexpr unsigned kI2cSda = 4;        // GP4
constexpr unsigned kI2cScl = 5;        // GP5
constexpr uint32_t kI2cHz = 50000;     // slow on purpose: sensor wires run out to the shield
constexpr uint8_t kBme280Addr = 0x76;  // 0x77 if the module's SDO jumper is high

// --- Wind vane: AS5600 on its own I2C bus ------------------------------------
// Read over I2C (angle + magnet status) because its analog OUT never reached
// GP26 on this build. I2C wants short wires: keep the vane within ~1 m.
constexpr unsigned kVaneI2c = 1;        // i2c1
constexpr unsigned kVaneI2cSda = 6;     // GP6, physical pin 9
constexpr unsigned kVaneI2cScl = 7;     // GP7, physical pin 10
constexpr uint32_t kVaneI2cHz = 50000;  // slow, like the BME280 bus
constexpr uint8_t kAs5600Addr = 0x36;

// --- Pulse sensors (Hall switches, open-drain, external 10k pull-up to 3V3) -
constexpr unsigned kAnemometerPin = 14;  // GP14, falling edge per magnet pass
constexpr unsigned kRainGaugePin = 15;   // GP15, falling edge per bucket tip

// --- Analog --------------------------------------------------------------
// GP26 / ADC0 (physical 31): free. The AS5600 OUT wire may still be on it; unused.
constexpr unsigned kBatteryPin = 27;     // GP27 / ADC1 <- battery via 100k/100k divider
constexpr unsigned kSolarPin = 28;       // GP28 / ADC2 <- panel via 220k/47k divider
// GP29 / ADC3 is wired on the Pico 2 board itself to VSYS/3 (the Pico's own supply).
constexpr unsigned kVsysPin = 29;

constexpr float kBatteryDivider = 2.0f;           // 100k / 100k
constexpr float kSolarDivider = (220.0f + 47.0f) / 47.0f;
constexpr float kVsysDivider = 3.0f;

// --- On-board ------------------------------------------------------------
constexpr unsigned kLedPin = 25;  // Pico 2 on-board LED

// --- External "running" LED ------------------------------------------------
// GP16 -> 330 ohm -> LED anode; LED cathode -> GND (pin 23). Blinked from the
// main loop, so it stops if the firmware hangs (then the watchdog resets it).
constexpr unsigned kHeartbeatLedPin = 16;  // GP16, physical pin 21
constexpr uint32_t kHeartbeatOnMs = 1000;
constexpr uint32_t kHeartbeatOffMs = 2000;

}  // namespace board
