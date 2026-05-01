#include <Adafruit_PN532.h>
#include <Arduino.h>
#include <NfcTag.h>
#include <StatusLeds.h>
#include <TagStore.h>
#include <Wire.h>

#include <cstring>

namespace {

constexpr uint8_t PIN_ADMIN = 13;   // Input pin for admin mode
constexpr uint8_t PIN_SAVE = 27;    // Input pin for saving a tag
constexpr uint8_t PIN_DELETE = 14;  // Input pin for deleting a tag

constexpr uint8_t PIN_RED_LED = 26;     // Output pin for red status LED
constexpr uint8_t PIN_GREEN_LED = 25;   // Output pin for green status LED
constexpr uint8_t PIN_YELLOW_LED = 33;  // Output pin for yellow status LED
constexpr uint8_t PIN_BLUE_LED = 32;    // Output pin for blue status LED

constexpr uint8_t PIN_NFC_SDA = 21;    // NFC SDA pin
constexpr uint8_t PIN_NFC_SCL = 22;    // NFC SCL pin
constexpr uint8_t PIN_NFC_IRQ = 4;     // NFC IRQ pin
constexpr uint8_t PIN_NFC_RESET = 23;  // NFC reset pin

constexpr uint16_t NFC_READ_TIMEOUT_MS = 100;
constexpr unsigned long TAG_REPEAT_DELAY_MS = 1000;
constexpr unsigned long PASSWORD_TIMEOUT_MS = 15000;
constexpr unsigned long ACCESS_GRANTED_HOLD_MS = 30000;

constexpr char ACCESS_PASSWORD[] = "1234";
constexpr size_t PASSWORD_BUFFER_SIZE = 8;
constexpr uint8_t MAX_PASSWORD_ATTEMPTS = 3;

enum class PasswordResult {
  Accepted,
  Rejected,
  TimedOut,
  Cancelled,
};

TagStore tagStore;  // In-memory storage for NFC tags (max 10 tags)
StatusLeds statusLeds(PIN_RED_LED, PIN_GREEN_LED, PIN_YELLOW_LED, PIN_BLUE_LED);

Adafruit_PN532 nfc(PIN_NFC_IRQ, PIN_NFC_RESET);

bool isInputActive(uint8_t pin) { return digitalRead(pin) == LOW; }

bool isAlarmResetRequested() { return isInputActive(PIN_ADMIN); }

void printModeHeader(const char *modeName) {
  Serial.print("========== ");
  Serial.print(modeName);
  Serial.println(" ==========");
  Serial.println("Scan tag first.");
  Serial.println("Waiting...");
}

void printTagInfo(const NfcTag &tag) {
  Serial.print("UID: ");
  for (size_t i = 0; i < tag.uidLen; i++) {
    if (tag.uid[i] < 0x10) Serial.print('0');
    Serial.print(tag.uid[i], HEX);
    if (i < tag.uidLen - 1) Serial.print(":");
  }
  Serial.println();
}

bool readTag(NfcTag &tag) {
  return nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, tag.uid, &tag.uidLen,
                                 NFC_READ_TIMEOUT_MS);
}

void waitForNextTag() {
  Serial.println("Next tag...");
  delay(TAG_REPEAT_DELAY_MS);  // Wait for a moment to avoid multiple detections
}

void waitForAccessReset() {
  delay(ACCESS_GRANTED_HOLD_MS);
  statusLeds.showUserMode();
}

void runAlarmLockout() {
  Serial.println("Alarm lockout.");
  Serial.println("Reset clears alarm.");
  statusLeds.showAlarmLockout(isAlarmResetRequested);
  Serial.println("Alarm lockout cleared.");
  statusLeds.showAdminMode();
}

void saveTag(const NfcTag &tag) {
  if (tagStore.contains(tag)) {
    Serial.println("Tag already saved.");
    statusLeds.showError();
  } else if (tagStore.add(tag)) {
    Serial.println("Tag saved.");
    statusLeds.showSuccess();
  } else {
    Serial.println("Tag storage is full.");
    statusLeds.showError();
  }
}

void deleteTag(const NfcTag &tag) {
  if (tagStore.remove(tag)) {
    Serial.println("Tag deleted.");
    statusLeds.showSuccess();
  } else {
    Serial.println("Tag not found in storage.");
    statusLeds.showError();
  }
}

bool readPassword(char *password, size_t passwordSize) {
  if (passwordSize == 0) { return false; }

  size_t index = 0;
  const unsigned long startMs = millis();
  password[0] = '\0';

  while (millis() - startMs < PASSWORD_TIMEOUT_MS) {
    statusLeds.update();
    if (isInputActive(PIN_ADMIN)) { return false; }

    while (Serial.available() > 0) {
      const char input = static_cast<char>(Serial.read());

      if (input == '\r') { continue; }

      if (input == '\n') {
        password[index] = '\0';
        return index > 0;
      }

      if (index < passwordSize - 1) {
        password[index++] = input;
        password[index] = '\0';
      }
    }

    delay(1);
  }

  return false;
}

PasswordResult waitForPassword() {
  char password[PASSWORD_BUFFER_SIZE];

  if (!readPassword(password, sizeof(password))) {
    return isInputActive(PIN_ADMIN) ? PasswordResult::Cancelled
                                    : PasswordResult::TimedOut;
  }

  return strcmp(password, ACCESS_PASSWORD) == 0 ? PasswordResult::Accepted
                                                : PasswordResult::Rejected;
}

PasswordResult waitForPasswordAttempts() {
  for (uint8_t attempt = 1; attempt <= MAX_PASSWORD_ATTEMPTS; attempt++) {
    Serial.print("Enter password (");
    Serial.print(attempt);
    Serial.print("/");
    Serial.print(MAX_PASSWORD_ATTEMPTS);
    Serial.println("):");

    const PasswordResult result = waitForPassword();

    if (result == PasswordResult::Accepted ||
        result == PasswordResult::Cancelled ||
        result == PasswordResult::TimedOut) {
      return result;
    }

    if (attempt < MAX_PASSWORD_ATTEMPTS) {
      Serial.println("Wrong password.");
      statusLeds.showError();
    }
  }

  return PasswordResult::Rejected;
}

bool waitForTagAction(const NfcTag &tag) {
  printTagInfo(tag);
  Serial.println("SAVE add | DEL remove");
  statusLeds.showWaitingForAction();

  while (true) {
    statusLeds.update();

    if (!isInputActive(PIN_ADMIN)) {
      statusLeds.clearWaitingForAction();
      return false;
    }

    if (isInputActive(PIN_SAVE)) {
      statusLeds.clearWaitingForAction();
      saveTag(tag);
      break;
    }

    if (isInputActive(PIN_DELETE)) {
      statusLeds.clearWaitingForAction();
      deleteTag(tag);
      break;
    }

    delay(1);
  }

  waitForNextTag();
  return true;
}

void runAdminMode() {
  printModeHeader("ADMIN");
  statusLeds.showAdminMode();

  while (isInputActive(PIN_ADMIN)) {
    statusLeds.update();

    NfcTag tag;
    if (!readTag(tag)) { continue; }

    if (!waitForTagAction(tag)) { break; }
  }

  Serial.println("Admin mode ended.");
}

void checkAccess(const NfcTag &tag) {
  printTagInfo(tag);
  statusLeds.showTagRead();

  if (tagStore.contains(tag)) {
    Serial.println("Tag recognized.");
    statusLeds.showTagRecognized();

    const PasswordResult passwordResult = waitForPasswordAttempts();

    if (passwordResult == PasswordResult::Cancelled) {
      Serial.println("Password cancelled.");
      statusLeds.showUserMode();
      return;
    }

    if (passwordResult == PasswordResult::Accepted) {
      Serial.println("Access granted.");
      statusLeds.showAccessGranted();
      waitForAccessReset();
    } else {
      if (passwordResult == PasswordResult::TimedOut) {
        Serial.println("Password timeout.");
      }
      Serial.println("Access denied.");
      if (passwordResult == PasswordResult::Rejected) {
        runAlarmLockout();
        return;
      } else {
        statusLeds.showAccessDenied();
      }
    }
  } else {
    Serial.println("Access denied.");
    statusLeds.showAccessDenied();
  }

  waitForNextTag();
}

void runUserMode() {
  printModeHeader("USER");
  statusLeds.showUserMode();

  while (!isInputActive(PIN_ADMIN)) {
    statusLeds.update();

    NfcTag tag;
    if (!readTag(tag)) { continue; }

    checkAccess(tag);
  }
}

}  // namespace

void setup() {
  // Set up pin modes
  pinMode(PIN_ADMIN, INPUT_PULLUP);
  pinMode(PIN_SAVE, INPUT_PULLUP);
  pinMode(PIN_DELETE, INPUT_PULLUP);
  statusLeds.begin();

  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("\nInitializing NFC reader...");

  Wire.begin(PIN_NFC_SDA, PIN_NFC_SCL);
  nfc.begin();  // Initialize the NFC reader

  // Check if the NFC reader is connected
  uint32_t version = nfc.getFirmwareVersion();
  if (!version) {
    Serial.println("Didn't find PN532 board");
    while (true) {}
  }

  nfc.SAMConfig();  // Configure the NFC reader
  Serial.println("NFC reader initialized.\n");

  statusLeds.showStartup();
}

void loop() {
  if (isInputActive(PIN_ADMIN)) {
    runAdminMode();
  } else {
    runUserMode();
  }
}
