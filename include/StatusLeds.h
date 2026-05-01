#ifndef STATUS_LEDS_H
#define STATUS_LEDS_H

#include <Arduino.h>

class StatusLeds {
public:
  StatusLeds(uint8_t redPin, uint8_t greenPin, uint8_t yellowPin,
             uint8_t bluePin);

  void begin();
  void update();
  void showStartup();
  void showAdminMode();
  void showUserMode();
  void showSuccess();
  void showError();
  void showWaitingForAction();
  void clearWaitingForAction();
  void showTagRead();
  void showTagRecognized();
  void showAccessGranted();
  void showAccessDenied();
  void showAlarmLockout(bool (*shouldStop)());

private:
  void allOff() const;
  void allOn() const;
  void blueOn() const;
  void set(bool red, bool green, bool yellow, bool blue) const;
  void blink(uint8_t pin, size_t times, unsigned long intervalMs);
  void wait(unsigned long durationMs);
  void setRed(bool isOn) const;
  void setGreen(bool isOn) const;
  void setYellow(bool isOn);

  uint8_t _redPin;
  uint8_t _greenPin;
  uint8_t _yellowPin;
  uint8_t _bluePin;

  bool _isYellowBlinkEnabled = false;
  bool _isYellowOn = false;
  unsigned long _lastYellowBlinkMs = 0;
};

#endif
