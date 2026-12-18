#pragma once

#include "Code.hpp"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

class Guess {
public:
  Guess(std::string guessString);
  Guess(Code guessCode);
  Guess();

  Code getCode();

  float evaluateStrength(array<uint16_t, 21> pinDistribution);
  array<uint16_t, 21> getPinDistribution(vector<Code> codeSpace);

  static Guess fromCodeSpace(vector<Code> codeSpace);

private:
  Code guessCode;
  std::array<uint16_t, 21> pinBuckets;
};
