#pragma once
#include "Code.hpp"
#include "Guess.hpp"
#include <vector>

class GuessResult {
  public:
    GuessResult(Guess guess, struct Pins resultPins);
    vector<Code> narrowCodeSpace(vector<Code> codeSpace);
    Guess getGuess();
    Pins getResultPins();

  private:
    Guess guess;
    Pins resultPins;
};
