#include "GuessResult.hpp"
#include "Code.hpp"
#include "Guess.hpp"
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <vector>

GuessResult::GuessResult(Guess guess, Pins resultPins) : guess(guess), resultPins(resultPins) {}

vector<Code> GuessResult::narrowCodeSpace(vector<Code> codeSpace) {
  uint8_t resultPinsBucket = Code::getPinsBucket(resultPins);
  Code guessCode = this->guess.getCode();

  std::vector<Code> newCodeSpace;

  std::copy_if(begin(codeSpace), end(codeSpace), std::back_inserter(newCodeSpace), [guessCode, resultPinsBucket] (Code &code) {
    return Code::getPinsBucket(code.getPins(guessCode)) == resultPinsBucket;
  });

  return newCodeSpace;
}

Guess GuessResult::getGuess() {
  return this->guess;
}

Pins GuessResult::getResultPins() {
  return this->resultPins;
}
