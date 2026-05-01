# NFC Alarm System

ESP32-only recreation of an academic NFC alarm system using a PN532 reader,
tag enrollment, password verification, LED status feedback, and alarm lockout
behavior.

The original project used separate Arduino and HiFive1 boards. This version
consolidates the NFC, access-control, password, and alarm logic into one
organized PlatformIO firmware project for an ESP32 Dev Module.

## Features

- PN532 NFC tag reading over I2C
- Admin mode for saving and deleting authorized NFC tags
- User mode for tag authentication
- Serial password verification after a recognized tag
- Three-attempt password limit
- Indefinite alarm lockout after repeated failed attempts
- Red, yellow, green, and blue LED status indicators

## Hardware

- ESP32 Dev Module
- PN532 V3 NFC reader
- NFC card or keychain transponder
- 4 LEDs with current-limiting resistors
- 3 push buttons or switches

See [Hardware](docs/hardware.md) for the full parts list, wiring notes, and
pinout table.

## Project Background

This project recreates the main behavior of an earlier Arduino + HiFive1 NFC
alarm-system project on a single ESP32. The goal is to keep the original access
control and alarm flow while making the firmware easier to build, maintain, and
demonstrate.

See [Original Project](docs/original-project.md) for more context.

## Build and Upload

This project uses PlatformIO with the Arduino framework.

```sh
pio run
pio run --target upload
pio device monitor
```

The serial monitor runs at `115200` baud.

## Demo Flow

1. Activate admin mode.
2. Scan an NFC tag.
3. Use the save control to enroll the tag.
4. Return to user mode.
5. Scan the saved tag.
6. Enter the password in the serial monitor.
7. Confirm that the green LED indicates access granted.
8. Try three incorrect passwords to trigger alarm lockout.

The current demo password is defined in firmware as `1234`.

## Current Limitations

- Saved NFC tags are stored in RAM and clear after reset or power loss.
- Password entry currently uses the serial monitor.
- The password is hardcoded in firmware.
- Alarm escalation is represented with LED lockout behavior.

## Future Improvements

- Store authorized tags in ESP32 non-volatile storage.
- Replace serial password entry with a keypad.
- Add a buzzer or siren output.
- Add Wi-Fi notification support.
- Add a wiring diagram and demo photos.
