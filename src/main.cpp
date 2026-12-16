#include "Code.hpp"
#include <cstdint>
#include <iostream>
#include <string>
#include <ranges>

using namespace std;

int main (int argc, char *argv[]) {
  if (argc == 1) {
    // If the program is called with no arguments, default to player as breaker with easy code
    Code answer = Code({0, 1, 2, 3, 4});
    string guess;
    while (true) {
      do { 
        cout << "Enter a guess" << endl;
        cin >> guess; 
        guess = guess.substr(0, 5);
      } while (guess.length() != 5); // Repeat while guess is invalid

      array<uint8_t, 5> guessVals;
      for (int i = 0; i < 5; i++) {
        guessVals[i] = guess.at(i) - '0';
      }

      Code guessCode = Code(guessVals);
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
