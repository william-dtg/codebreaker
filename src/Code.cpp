#include "Code.hpp"
#include <algorithm>
#include <array>
#include <cstdint>

namespace {
  array<uint8_t, 7> calculateFrequencies(array<uint8_t, 5> values) {
    array<uint8_t, 7> frequencies{};
    for (uint8_t val : values) ++frequencies[val];
    return frequencies;
  }
}

Code::Code(array<uint8_t, 5> values) 
  : values(std::move(values)),
  frequencies(calculateFrequencies(this->values)) {
}

array<uint8_t, 5> Code::getValues() {
  return this->values;
}

array<uint8_t, 7> Code::getFrequencies() {
  return this->frequencies;
}

struct Pins Code::getPins(Code other) {
  struct Pins pins;
  pins.white = 0;
  pins.black = 0;

  // Count all common pins
  for (int i = 0; i < 7; i++) {
    pins.white += std::min(this->frequencies[i], other.getFrequencies()[i]);
  }

  // Count black pins
  for (int i = 0; i < 5; i++) {
    if (this->values[i] == other.getValues()[i]) ++pins.black;
  }

  // Set white pins
  pins.white -= pins.black;
  return pins;
}

uint8_t Code::getPinsBucket(Pins pins) {
  return pins.white + 21 - (7 - pins.black)*(6 - pins.black)/2;
}
