#include "Code.hpp"
#include "Guess.hpp"
#include "GuessResult.hpp"
#include <cstdint>
#include <iostream>
#include <string>

using namespace std;

Guess getHumanGuess() {
  string guessString;
  while (true) {
    do { 
      cout << "Enter a guess" << endl;
      cin >> guessString; 
      guessString = guessString.substr(0, 5);
    } while (guessString.length() != 5); // Repeat while guess is invalid

    return Guess(guessString);
  }
}

Code getHumanCode() {
  string codeString;
  while (true) {
    do { 
      cout << "Enter a code to set as your password" << endl;
      cin >> codeString; 
      codeString = codeString.substr(0, 5);
    } while (codeString.length() != 5); // Repeat while guess is invalid

    return Guess(codeString).getCode();
  }
}

int main (int argc, char *argv[]) {
  bool humanBreaker;
  bool breakerSet = false;

  bool humanMaker;
  bool makerSet = false;

  string humanBreakerArg("--human-breaker");
  string humanMakerArg("--human-maker");
  string computerBreakerArg("--computer-breaker");
  string computerMakerArg("--computer-maker");

  if (argc == 1) {
    // If the program is called with no arguments, default to human breaker computer maker
    humanBreaker = true;
    humanMaker = false;
  } else {
    for (int i = 1; i < argc; i++) {
      bool validArg = true;
      bool malformedArg = false;
      string argString (argv[i]);

      if (argString.compare(humanBreakerArg) == 0) {
        humanBreaker = true;
        if (breakerSet) validArg = false;
        breakerSet = true;
      } else if (argString.compare(humanMakerArg) == 0){
        humanMaker = true;
        if (makerSet) validArg = false;
        makerSet = true;
      } else if (argString.compare(computerBreakerArg) == 0){
        humanBreaker = false;
        if (breakerSet) validArg = false;
        breakerSet = true;
      } else if (argString.compare(computerMakerArg) == 0){
        humanMaker = false;
        if (makerSet) validArg = false;
        makerSet = true;
      } else {
        validArg = false;
        malformedArg = true;
      }

      if (!validArg) {
        if (malformedArg) {
          cout << "'" << argString << "' is not a valid argument" << endl;
        } else {
          cout << "'" << argString << "' conflicts with a previous argument" << endl;
        }
        return 0;
      }
    }
  }

  Code answer = humanMaker ? getHumanCode() : Code::generateRandomCode();

  bool gameOver = false;
  int guessesRequired = 0;

  vector<Code> currentCodeSpace = Code::generateStartingCodeSpace();

  while (!gameOver) {
    guessesRequired++;
    Guess guess = humanBreaker ? getHumanGuess() : Guess::fromCodeSpace(currentCodeSpace);
    if (!humanBreaker) {
      for (uint8_t val : guess.getCode().getValues()) {
        cout << std::to_string(val);
      }
      cout << endl;
    }

    auto pinDistribution = guess.getPinDistribution(currentCodeSpace);
    float expectedEliminatedPortion = guess.evaluateStrength(pinDistribution);

    cout << "Expected eliminated portion: " << expectedEliminatedPortion << endl;
    cout << "Pin distribution: " << endl;

    for (uint16_t pins : pinDistribution) {
      cout << pins << " ";
    }

    cout << endl;

    Code guessCode = guess.getCode();
    struct Pins pins = answer.getPins(guessCode);

    int previousCodeSpaceSize = currentCodeSpace.size();

    GuessResult guessResult = GuessResult(guess, pins);

    currentCodeSpace = guessResult.narrowCodeSpace(currentCodeSpace);

    cout << "White pins: " << int(pins.white) << endl;
    cout << "Black pins: " << int(pins.black) << endl;

    float actualEliminatedPortion = 1.0f - ((float) currentCodeSpace.size()/ (float) previousCodeSpaceSize);

    cout << "Actual eliminated portion: " << actualEliminatedPortion << endl;

    if (pins.black == 5) {
      cout << "Congratulations, you got the answer in " << guessesRequired << " guesses!" << endl;
      gameOver = true;
    }
  }
  return 0;
}
