#pragma once
#include <array>
#include <cstdint>
#include <vector>

using namespace std;

struct Pins {
  uint8_t black;
  uint8_t white;
};

class Code {
public:
  Code(array<uint8_t, 5> values);
  Code(uint16_t index);

  array<uint8_t, 5>& getValues();
  array<uint8_t, 7>& getFrequencies();

  uint16_t getIndex();
  struct Pins getPins(Code other);

  static uint8_t getPinsBucket(struct Pins pins);
  static vector<Code> generateStartingCodeSpace();
  static Code generateRandomCode();

private:
  array<uint8_t, 5> values;
  alignas(8) array<uint8_t, 7> frequencies;
};
