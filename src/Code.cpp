#include "Code.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <ranges>
#include <cstdint>
#include <vector>

namespace {
  array<uint8_t, 7> calculateFrequencies(array<uint8_t, 5> values) {
    array<uint8_t, 7> frequencies{};
    for (uint8_t val : values) ++frequencies[val];
    return frequencies;
  }

  array<uint8_t, 5> valuesFromIndex(uint16_t index) {
    array<uint8_t, 5> values = {0};
    for (int i = 4; i >= 0 ; i--) {
      values[i] = index / pow(7, i);
      index -= values[i] * pow(7, i);
    }
    return values;
  }
}

Code::Code(array<uint8_t, 5> values) 
  : values(std::move(values)),
  frequencies(calculateFrequencies(this->values)) {
}

Code::Code(uint16_t index) : Code(valuesFromIndex(index)) {}

array<uint8_t, 5>& Code::getValues() {
  return this->values;
}

array<uint8_t, 7>& Code::getFrequencies() {
  return frequencies;
}

// NOTE this is pretty weird
// The compiler tries to optimize this function with SSE
// In particular the PMINUB instruction looks like it was made for this function
// But for only a few bytes this turns out to be much slower 
// So we tell the compiler not to make this optimization and the code goes faster
// Usually its me trying something clever and making things slower but this time it's the compiler.
__attribute__((optimize("no-tree-vectorize")))
struct Pins Code::getPins(Code other) {
  struct Pins pins;
  pins.white = 0;
  pins.black = 0;

  array<uint8_t, 5> otherValues = other.getValues();
  array<uint8_t, 7> otherFrequencies = other.getFrequencies();

  // Count all common pins
  #pragma GCC unroll 7
  for (int i = 0; i < 7; i++) {
    pins.white += std::min(frequencies[i], otherFrequencies[i]);
  }

  // Count black pins
  #pragma GCC unroll 5
  for (int i = 0; i < 5; i++) {
    pins.black += (values[i] == otherValues[i]);
  }

  // Set white pins
  pins.white -= pins.black;
  return pins;
}

uint8_t Code::getPinsBucket(Pins pins) {
  // There is a test in PinMappingsTest to show this is bijective on [0, 20]
  // so understanding the formula is not important...
  //
  // But if you must know given two pin arrangmenets P1 and P2
  // bucket(P1) > bucket(P2) if 
  //  P1.black > P2.black or 
  //  P1.black = P2.black and P1.white > P2.white
  //
  // With 0 black pins there are 6 combinations [0, 5] white pins
  // So the first black pin contributes 6, then with one black pin [0, 4] => 5
  // white pin combinations so the second black pin contributes 5 and so on.
  // This gives the contribution to black pins as sum [6-black, 6] which is
  // the sixth triangle number minus the 6-blackth triangle number
  // = 6*7/2 - (6-black)*(7-black)/2 = 21 - (7-black)*(6-black)
  //
  // Then each white pin just contributes 1 hence the formula below.
  return pins.white + 21 - (7 - pins.black)*(6 - pins.black)/2;
}

uint16_t Code::getIndex() {
  uint16_t index = 0;
  for (int i = 0; i < 5; i++) {
    index += this->values[i] * pow(7, i);
  }
  return index;
}

vector<Code> Code::generateStartingCodeSpace() {
  // Generate all possible answers later given the already obtained info (for now assume nothing)
  uint16_t permutations = 7 * 7 * 7 * 7 * 7;
  auto codeView = ranges::views::iota(0, 7 * 7 * 7 * 7 * 7) // All codes [0, 7^5)
    | std::views::transform([](int x) {
        return Code(x);
      });

  vector<Code> codes(codeView.begin(), codeView.end());
  return codes;
}

Code Code::generateRandomCode() {
  array<uint8_t, 5> values = {};
  for (int i = 0; i < 5; i++) {
    values[i] = std::rand() % 7;
  }
  return Code(values);
}
