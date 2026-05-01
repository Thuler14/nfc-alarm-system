#ifndef NFC_TAG_H
#define NFC_TAG_H

#include <Arduino.h>

#include <cstring>

struct NfcTag {
  static constexpr uint8_t MAX_UID_LENGTH = 7;

  uint8_t uid[MAX_UID_LENGTH] = {};  // UID of the tag
  uint8_t uidLen = 0;                // Length of the UID

  bool matches(const NfcTag &other) const {
    return uidLen == other.uidLen && memcmp(uid, other.uid, uidLen) == 0;
  }
};

#endif
