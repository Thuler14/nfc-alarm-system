#include <StatusLeds.h>

namespace {

constexpr uint8_t LED_ON = HIGH;
constexpr uint8_t LED_OFF = LOW;

constexpr unsigned long STARTUP_TEST_MS = 500;
constexpr unsigned long ACTION_FEEDBACK_BLINK_MS = 250;
constexpr unsigned long ACCESS_FEEDBACK_BLINK_MS = 250;
constexpr unsigned long TAG_READ_BLINK_MS = 250;
constexpr unsigned long WAITING_ACTION_BLINK_MS = 500;
constexpr unsigned long ALARM_BLINK_MS = 150;
constexpr unsigned long UPDATE_STEP_MS = 10;

constexpr size_t ACTION_FEEDBACK_BLINKS = 4;
constexpr size_t TAG_READ_BLINKS = 4;
constexpr size_t ACCESS_FEEDBACK_BLINKS = 4;

}  // namespace

StatusLeds::StatusLeds(uint8_t redPin, uint8_t greenPin, uint8_t yellowPin,
                       uint8_t bluePin)
    : _redPin(redPin), _greenPin(greenPin), _yellowPin(yellowPin),
      _bluePin(bluePin) {}

void StatusLeds::begin() {
  pinMode(_redPin, OUTPUT);
  pinMode(_greenPin, OUTPUT);
  pinMode(_yellowPin, OUTPUT);
  pinMode(_bluePin, OUTPUT);

  allOff();
}

void StatusLeds::update() {
  const unsigned long now = millis();

  if (_isYellowBlinkEnabled &&
      now - _lastYellowBlinkMs >= WAITING_ACTION_BLINK_MS) {
    _lastYellowBlinkMs = now;
    setYellow(!_isYellowOn);
  }
}

void StatusLeds::showStartup() {
  _isYellowBlinkEnabled = false;
  allOn();
  delay(STARTUP_TEST_MS);
  allOff();
  _isYellowOn = false;
}

void StatusLeds::showAdminMode() {
  _isYellowBlinkEnabled = false;
  blueOn();
  setYellow(false);
}

void StatusLeds::showUserMode() {
  _isYellowBlinkEnabled = false;
  allOff();
  _isYellowOn = false;
}

void StatusLeds::showSuccess() {
  blink(_greenPin, ACTION_FEEDBACK_BLINKS, ACTION_FEEDBACK_BLINK_MS);
}

void StatusLeds::showError() {
  blink(_redPin, ACTION_FEEDBACK_BLINKS, ACTION_FEEDBACK_BLINK_MS);
}

void StatusLeds::showWaitingForAction() {
  _isYellowBlinkEnabled = true;
  _lastYellowBlinkMs = millis();
  setYellow(true);
}

void StatusLeds::clearWaitingForAction() {
  _isYellowBlinkEnabled = false;
  setYellow(false);
}

void StatusLeds::showTagRead() {
  blink(_yellowPin, TAG_READ_BLINKS, TAG_READ_BLINK_MS);
}

void StatusLeds::showTagRecognized() {
  _isYellowBlinkEnabled = false;
  setYellow(true);
  setRed(false);
}

void StatusLeds::showAccessGranted() {
  _isYellowBlinkEnabled = false;
  setYellow(false);
  setRed(false);
  blink(_greenPin, ACCESS_FEEDBACK_BLINKS, ACCESS_FEEDBACK_BLINK_MS);
  setGreen(true);
}

void StatusLeds::showAccessDenied() {
  _isYellowBlinkEnabled = false;
  setYellow(false);
  blink(_redPin, ACCESS_FEEDBACK_BLINKS, ACCESS_FEEDBACK_BLINK_MS);
}

void StatusLeds::showAlarmLockout(bool (*shouldStop)()) {
  _isYellowBlinkEnabled = false;
  setYellow(false);

  while (!shouldStop()) {
    digitalWrite(_redPin, LED_ON);
    digitalWrite(_bluePin, LED_OFF);
    wait(ALARM_BLINK_MS);
    if (shouldStop()) { break; }

    digitalWrite(_redPin, LED_OFF);
    digitalWrite(_bluePin, LED_ON);
    wait(ALARM_BLINK_MS);
  }

  allOff();
}

void StatusLeds::allOff() const { set(false, false, false, false); }

void StatusLeds::allOn() const { set(true, true, true, true); }

void StatusLeds::blueOn() const { set(false, false, false, true); }

void StatusLeds::set(bool red, bool green, bool yellow, bool blue) const {
  digitalWrite(_redPin, red ? LED_ON : LED_OFF);
  digitalWrite(_greenPin, green ? LED_ON : LED_OFF);
  digitalWrite(_yellowPin, yellow ? LED_ON : LED_OFF);
  digitalWrite(_bluePin, blue ? LED_ON : LED_OFF);
}

void StatusLeds::setRed(bool isOn) const {
  digitalWrite(_redPin, isOn ? LED_ON : LED_OFF);
}

void StatusLeds::setGreen(bool isOn) const {
  digitalWrite(_greenPin, isOn ? LED_ON : LED_OFF);
}

void StatusLeds::setYellow(bool isOn) {
  _isYellowOn = isOn;
  digitalWrite(_yellowPin, isOn ? LED_ON : LED_OFF);
}

void StatusLeds::blink(uint8_t pin, size_t times, unsigned long intervalMs) {
  for (size_t i = 0; i < times; i++) {
    digitalWrite(pin, LED_ON);
    wait(intervalMs);
    digitalWrite(pin, LED_OFF);
    wait(intervalMs);
  }
}

void StatusLeds::wait(unsigned long durationMs) {
  const unsigned long startMs = millis();

  while (millis() - startMs < durationMs) {
    update();

    const unsigned long elapsedMs = millis() - startMs;
    if (elapsedMs >= durationMs) { break; }

    const unsigned long remainingMs = durationMs - elapsedMs;
    delay(remainingMs < UPDATE_STEP_MS ? remainingMs : UPDATE_STEP_MS);
  }
}
