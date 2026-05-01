# Hardware

This project uses a single ESP32 Dev Module with a PN532 NFC reader, four status
LEDs, and three input controls.

## Parts

- ESP32 Dev Module
- PN532 V3 NFC reader
- NFC card or keychain transponder
- Red LED
- Green LED
- Yellow LED
- Blue LED
- 4 current-limiting resistors, typically 220 ohm
- 3 push buttons or switches
- Breadboard and jumper wires

## ESP32 Pinout

| Function         | ESP32 Pin | Direction | Notes                                    |
| ---------------- | --------- | --------- | ---------------------------------------- |
| Admin mode input | GPIO 13   | Input     | Active low, uses `INPUT_PULLUP`          |
| Save tag input   | GPIO 27   | Input     | Active low, uses `INPUT_PULLUP`          |
| Delete tag input | GPIO 14   | Input     | Active low, uses `INPUT_PULLUP`          |
| Red LED          | GPIO 26   | Output    | Access denied and alarm feedback         |
| Green LED        | GPIO 25   | Output    | Access granted and success feedback      |
| Yellow LED       | GPIO 33   | Output    | Tag read and waiting-for-action feedback |
| Blue LED         | GPIO 32   | Output    | Admin mode and alarm feedback            |
| PN532 SDA        | GPIO 21   | I2C       | NFC data line                            |
| PN532 SCL        | GPIO 22   | I2C       | NFC clock line                           |
| PN532 IRQ        | GPIO 4    | Input     | PN532 interrupt pin                      |
| PN532 RST0       | GPIO 23   | Output    | PN532 reset pin                          |

## Wiring Notes

- Connect each button or switch between its ESP32 input pin and ground.
- The firmware enables internal pull-up resistors, so each input is active when
  pulled low.
- Connect each LED through a current-limiting resistor.
- Connect all module grounds together.
- Power the PN532 according to the specific breakout board requirements.

## LED Meaning

| LED    | Meaning                                            |
| ------ | -------------------------------------------------- |
| Blue   | Admin mode, alarm lockout feedback                 |
| Yellow | Tag detected, waiting for admin save/delete action |
| Green  | Tag saved, tag deleted, or access granted          |
| Red    | Error, access denied, alarm lockout feedback       |

## Alarm Lockout

After the maximum number of incorrect password attempts, the system enters an
indefinite alarm lockout. The red and blue LEDs alternate until the alarm is
cleared by reset or admin action.
