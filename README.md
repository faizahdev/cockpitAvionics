# cockpitAvionics

A small model of an aircraft avionics system built on an Arduino Mega 2560. The goal is for me to gain a working understanding of how an aircraft senses its attitude (pitch and roll) using an inertial measurement unit (IMU), the GY-521. I am working on displaying it on cockpit instruments (a basic LCD1602 module), issuing warnings, and eventually running a servo-driven autopilot.

## Hardware

| Part | Role |
|---|---|
| Arduino Mega 2560 | Flight computer |
| GY-521 | IMU / attitude sensor |

## Wiring 
|   GY-521   |   Mega   |
|---|---|
| VCC        | 5V       |
| GND        | GND      |
| SCL        | 21 (SCL) |
| SDA        | 20 (SDA) |

![Schematic](images/cockpit.svg)

## Build log 
**Day 1:** Read raw accelerometer data from the GY-521 over the I2C (Inter-Integrated Circuit) protocol. In `setup()`, I started communication with the sensor and woke it up by writing 0 to its power register (0x6B). In `loop()`, I requested 6 bytes starting at register 0x3B and combined each pair of bytes into 16-bit x, y and z acceleration values. I then drew the wiring schematic in KiCad.

Axis map(X arrow = nose, chip facing up):
- ax -> pitch (+ = nose up)
- ay -> roll (+ = right wing down)
- az ≈ +16384 when level (1 g)