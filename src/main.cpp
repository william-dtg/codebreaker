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

Pins getHumanPins() {
  string pinString;
  while (true) {
    do { 
      cout << "What pins does this answer give?" << endl;
      cout << "Format your answer like '<black><white>'" << endl;
      cin >> pinString; 
      cout << pinString.length() << endl;
    } while (pinString.length() != 2
        || '0' > pinString.at(0)
        || '0' > pinString.at(1)
        || '6' < pinString.at(0)
        || '6' < pinString.at(1)
    ); // Repeat while guess is invalid

    uint8_t black = pinString.at(0) - '0';
    uint8_t white = pinString.at(1) - '0';

    return Pins{black, white};
  }
}

int main (int argc, char *argv[]) {
  bool humanBreaker;
  bool breakerSet = false;

  bool humanMaker;
  bool makerSet = false;
  bool pinsOnly = false;
  bool guessDetails = false;

  string humanBreakerArg("--human-breaker");
  string humanMakerArg("--human-maker");
  string computerBreakerArg("--computer-breaker");
  string computerMakerArg("--computer-maker");
  string pinsOnlyArg("--pins-only");
  string guessDetailsArg("--guess-details");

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
      } else if (argString.compare(pinsOnlyArg) == 0){
        pinsOnly = true;
      } else if (argString.compare(guessDetailsArg) == 0){
        guessDetails = true;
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
    if (pinsOnly && !humanMaker) {
      cout << "'--pins-only' option is only valid with a human maker" << endl;
      return 0;
    }
  }

  // Generate a random answer if human maker and pins only, this answer is not used
  Code answer = humanMaker && !pinsOnly ? getHumanCode() : Code::generateRandomCode();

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

    if (guessDetails) {
      cout << "Expected eliminated portion: " << expectedEliminatedPortion << endl;
      cout << "Pin distribution: " << endl;

      for (uint16_t pins : pinDistribution) {
        cout << pins << " ";
      }

      cout << endl;
    }

    Code guessCode = guess.getCode();
    struct Pins pins = pinsOnly ? getHumanPins(): answer.getPins(guessCode);

    int previousCodeSpaceSize = currentCodeSpace.size();

    GuessResult guessResult = GuessResult(guess, pins);

    currentCodeSpace = guessResult.narrowCodeSpace(currentCodeSpace);

    cout << "White pins: " << int(pins.white) << endl;
    cout << "Black pins: " << int(pins.black) << endl;

    if (guessDetails) {
      float actualEliminatedPortion = 1.0f - ((float) currentCodeSpace.size()/ (float) previousCodeSpaceSize);
      cout << "Actual eliminated portion: " << actualEliminatedPortion << endl;
    }

    if (pins.black == 5) {
      cout << "Congratulations, you got the answer in " << guessesRequired << " guesses!" << endl;
      gameOver = true;
    }
  }
  return 0;
}
