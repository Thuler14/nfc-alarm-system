#ifndef TAG_STORE_H
#define TAG_STORE_H

#include <Arduino.h>

#include "NfcTag.h"

class TagStore {
public:
  static constexpr size_t MAX_TAGS = 10;

  bool add(const NfcTag &tag);
  bool remove(const NfcTag &tag);
  bool contains(const NfcTag &tag) const;
  size_t count() const;
  bool isFull() const;

private:
  int findIndex(const NfcTag &tag) const;

  NfcTag _tags[MAX_TAGS];  // Array to store tags
  size_t _count = 0;       // Current number of stored tags
};

#endif
