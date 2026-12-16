#include <cstdint>
#include <iostream>
#include <string>
#include <ranges>

using namespace std;

int main (int argc, char *argv[]) {
  if (argc == 1) {
    // If the program is called with no arguments, default to player as breaker with easy code
    char answer[5] = {'1', '2', '3', '4', '5'};
    string guess;
    while (true) {
      do { 
        cout << "Enter a guess" << endl;
        cin >> guess; 
        guess = guess.substr(0, 5);
      } while (guess.length() != 5); // Repeat while guess is invalid

      uint8_t answerFrequencies[7] = {1, 1, 1, 1, 1, 0, 0};
      uint8_t guessFrequencies[7] = {0};

      uint8_t whites = 0;
      uint8_t blacks = 0;

      for (auto [guess, answer] : views::zip(guess, answer)) {
        guessFrequencies[guess - '1']++;
        if (guess == answer) {
          blacks++;
        } else if (guessFrequencies[guess - '1'] <= answerFrequencies[guess - '1']) {
          whites++;
        }
      }
      if (blacks == 5) {
        cout << "Congratulations, you got the answer!" << endl;
        return 0;
      }
      cout << "White pins: " << int(whites) << endl;
      cout << "Black pins: " << int(blacks) << endl;
    }
  }
}
