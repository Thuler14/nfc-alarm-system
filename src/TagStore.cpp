#include <TagStore.h>

bool TagStore::add(const NfcTag &tag) {
  if (findIndex(tag) != -1) { return false; }
  if (isFull()) { return false; }

  _tags[_count++] = tag;
  return true;
}

bool TagStore::remove(const NfcTag &tag) {
  const int index = findIndex(tag);
  if (index == -1) { return false; }

  for (size_t i = static_cast<size_t>(index); i < _count - 1; i++) {
    _tags[i] = _tags[i + 1];
  }

  _count--;
  return true;
}

bool TagStore::contains(const NfcTag &tag) const {
  return findIndex(tag) != -1;
}

size_t TagStore::count() const { return _count; }

bool TagStore::isFull() const { return _count >= MAX_TAGS; }

int TagStore::findIndex(const NfcTag &tag) const {
  for (size_t i = 0; i < _count; i++) {
    if (_tags[i].matches(tag)) { return i; }
  }

  return -1;
}
