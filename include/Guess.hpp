#pragma once

#include "Code.hpp"
#include <array>
#include <cstdint>
#include <string>

class Guess {
public:
  Guess(std::string guessString);
  Guess(Code guessCode);
  Code getCode();
  float evaluateStrength();
  array<uint16_t, 21> getPinDistribution();

private:
  Code guessCode;
  std::array<uint16_t, 21> pinBuckets;
};
