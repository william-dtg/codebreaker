#include "Guess.hpp"
#include "Code.hpp"
#include <string>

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

float Guess::evaluateStrength() {
  // Generate all possible answers later given the already obtained info (for now assume nothing)
  // Compare guessCode with all possible answers to get number of answers per pin bucket
  // Use some function on the pin bucket distribution to get the information per pin bucket
  // Calculate the expected value of the guess
  return 0.0f;
}
