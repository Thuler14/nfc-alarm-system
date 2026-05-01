# Original Project

This repository is an ESP32-only recreation of an academic NFC alarm system
project. The original version was built around two boards: an Arduino for the
PN532 NFC reader integration and a HiFive1 microcontroller for the alarm-system
logic.

The goal of this version is to preserve the main behavior of the original
project while making the hardware and firmware easier to build, maintain, and
demonstrate from a single board.

## Original Design Goals

- Read an NFC card or keychain transponder with a PN532 NFC reader.
- Store authorized NFC tag IDs.
- Grant access only after an accepted NFC tag and a correct password.
- Use LEDs to show system state and access results.
- Enter an alarm lockout state after too many incorrect password attempts.

## ESP32 Recreation

The ESP32 version consolidates the original two-board design into one firmware
project:

- The ESP32 handles NFC communication, tag storage, password checking, button
  input, and LED output.
- The PN532 reader is connected directly to the ESP32 over I2C.
- Admin mode allows NFC tags to be saved or deleted.
- User mode checks scanned tags against the saved list.
- A saved tag triggers password verification through the serial monitor.
- Three failed password attempts trigger an indefinite alarm lockout.

## Original vs Recreated Design

| Area               | Original Project     | ESP32 Recreation             |
| ------------------ | -------------------- | ---------------------------- |
| Main controller    | Arduino + HiFive1    | Single ESP32 Dev Module      |
| NFC reader         | PN532 V3             | PN532 V3                     |
| Tag authorization  | Tag UID based        | Tag UID based                |
| Password input     | UART terminal        | Serial monitor               |
| Alarm output       | LED lockout behavior | LED lockout behavior         |
| Firmware structure | Split across boards  | Organized PlatformIO project |

## Notes

Saved NFC tags are currently stored in RAM, so they are cleared when the ESP32
is reset or loses power.
