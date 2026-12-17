#include "Guess.hpp"
#include "Code.hpp"
#include <array>
#include <cstdint>
#include <ranges>
#include <string>
#include <vector>

using namespace std;

Code stringToGuessCode(string guessString) {
  array<uint8_t, 5> guessVals;
  for (int i = 0; i < 5; i++) {
    guessVals[i] = guessString.at(i) - '0';
  }

  return Code(guessVals);
}

Guess::Guess(Code guessCode) : guessCode(guessCode) {}
Guess::Guess(string guessString) : guessCode(stringToGuessCode(guessString)) {}

Code Guess::getCode() {
  return this->guessCode;
}

array<uint16_t, 21> Guess::getPinDistribution() {
  // Generate all possible answers later given the already obtained info (for now assume nothing)
  uint16_t permutations = 7 * 7 * 7 * 7 * 7;
  auto codeView = ranges::views::iota(0, 7 * 7 * 7 * 7 * 7) // All codes [0, 7^5)
    | std::views::transform([](int x) {
        return Code(x);
      });

  vector<Code> codes(codeView.begin(), codeView.end());

  // Compare guessCode with all possible answers to get number of answers per pin bucket
  array<uint16_t, 21> pinsBuckets {};
  for (Code code : codes) {
    pinsBuckets.at(Code::getPinsBucket(code.getPins(this->guessCode)))++;
  }

  return pinsBuckets;
}

float Guess::evaluateStrength() {
  array<uint16_t, 21> pinsBuckets = this->getPinDistribution();

  // Use some function on the pin bucket distribution to get the information per pin bucket to
  // Calculate the expected value of the guess (sum px * f(x))
  // We can start with portion eliminated (for now) which is sum buckets - this bucket
  float expectedEliminated = 0.0f;
  uint16_t totalCounted = 0;
  for (uint16_t count : pinsBuckets) {
    totalCounted += count;
  }

  for (uint16_t count : pinsBuckets) {
    expectedEliminated += ((float) count / (float) totalCounted) * ((float) (totalCounted - count) / totalCounted);
  }
  return expectedEliminated;
}
