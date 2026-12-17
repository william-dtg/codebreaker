#include "Code.hpp"
#include "Guess.hpp"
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
      cout << "Enter a code" << endl;
      cin >> codeString; 
      codeString = codeString.substr(0, 5);
    } while (codeString.length() != 5); // Repeat while guess is invalid

    return Guess(codeString).getCode();
  }
}

int main (int argc, char *argv[]) {
  bool humanBreaker;
  bool humanMaker;

  if (argc == 1) {
    // If the program is called with no arguments, default to human breaker computer maker
    humanBreaker = true;
    humanMaker = false;
  }

  Code answer = humanMaker ? getHumanCode() : Code({1,2,3,4,5});

  bool gameOver = false;

  while (!gameOver) {
    Guess guess = humanBreaker ? getHumanGuess() : Guess(answer);

    cout << "Guess strength: " << guess.evaluateStrength() << endl;
    cout << "Pin distribution: " << endl;

    for (uint16_t pins : guess.getPinDistribution()) {
      cout << pins << " ";
    }

    cout << endl;

    Code guessCode = guess.getCode();
    struct Pins pins = answer.getPins(guessCode);

    cout << "White pins: " << int(pins.white) << endl;
    cout << "Black pins: " << int(pins.black) << endl;

    if (pins.black == 5) {
      cout << "Congratulations, you got the answer!" << endl;
      gameOver = true;
    }
  }
  return 0;
}
