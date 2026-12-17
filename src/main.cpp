#include "Code.hpp"
#include "Guess.hpp"
#include <cstdint>
#include <iostream>
#include <string>

using namespace std;

int main (int argc, char *argv[]) {
  if (argc == 1) {
    // If the program is called with no arguments, default to player as breaker with easy code
    Code answer = Code({0, 1, 2, 3, 4});
    string guessString;
    while (true) {
      do { 
        cout << "Enter a guess" << endl;
        cin >> guessString; 
        guessString = guessString.substr(0, 5);
      } while (guessString.length() != 5); // Repeat while guess is invalid

      Guess guess = Guess(guessString);

      cout << "Guess strength: " << guess.evaluateStrength() << endl;
      cout << "Pin distribution: " << endl;

      for (uint16_t pins : guess.getPinDistribution()) {
        cout << pins << " ";
      }

      cout << endl;

      Code guessCode = guess.getCode();
      struct Pins pins = answer.getPins(guessCode);

      if (pins.black == 5) {
        cout << "Congratulations, you got the answer!" << endl;
        return 0;
      }
      cout << "White pins: " << int(pins.white) << endl;
      cout << "Black pins: " << int(pins.black) << endl;
    }
  }
}
