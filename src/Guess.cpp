#include "Guess.hpp"
#include "Code.hpp"
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <string>
#include <thread>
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
Guess::Guess() : guessCode(Code({0,0,0,0,0})) {}

Code Guess::getCode() {
  return this->guessCode;
}

array<uint16_t, 21> Guess::getPinDistribution(vector<Code> codeSpace) {
  // Compare guessCode with all possible answers to get number of answers per pin bucket
  array<uint16_t, 21> pinsBuckets {};
  for (Code code : codeSpace) {
    pinsBuckets.at(Code::getPinsBucket(code.getPins(this->guessCode)))++;
  }

  return pinsBuckets;
}

float Guess::evaluateStrength(array<uint16_t, 21> pinDistribution) {
  // Use some function on the pin bucket distribution to get the information per pin bucket to
  // Calculate the expected value of the guess (sum px * f(x))
  // We can start with portion eliminated (for now) which is sum buckets - this bucket
  float expectedEliminated = 0.0f;
  uint16_t totalCounted = 0;
  for (uint16_t count : pinDistribution) {
    totalCounted += count;
  }

  for (uint16_t count : pinDistribution) {
    expectedEliminated += ((float) count / (float) totalCounted) * ((float) (totalCounted - count) / totalCounted);
  }
  return expectedEliminated;
}

Guess Guess::fromCodeSpace(vector<Code> codeSpace) {
  // If there is only one possible code, guess it
  if (codeSpace.size() == 1) {
    return Guess(codeSpace.at(0));
  }

  uint8_t nthreads = thread::hardware_concurrency();
  nthreads = nthreads <= 0 ? 1 : nthreads;

  vector<Guess> bestGuesses(nthreads);
  vector<float> bestEvaluations(nthreads);
  vector<thread> threads;

  auto processRange = [&](int begin, int end, Guess& bestGuess, float& bestEvaluation) {
    // Start with a best guess
    Guess thisGuess = Guess(Code(begin));
    float thisEvaluation = thisGuess.evaluateStrength(thisGuess.getPinDistribution(codeSpace));

    for (int i = begin + 1; i < end; i++) {
      Guess thisGuess = Guess(Code(i));
      float thisEvaluation = thisGuess.evaluateStrength(thisGuess.getPinDistribution(codeSpace));

      if (thisEvaluation > bestEvaluation) {
        bestGuess = thisGuess;
        bestEvaluation = thisEvaluation;
      }
    }
  };

  int chunk = pow(7, 5) / nthreads;

  for (int i = 0; i < nthreads; i++) {
    int begin = i * chunk;
    int end = (i == nthreads - 1) ? pow(7, 5) : begin + chunk;
    threads.emplace_back(processRange, begin, end, std::ref(bestGuesses[i]), std::ref(bestEvaluations[i]));
  }

  Guess bestGuess = Guess();
  float bestEvaluation = -1.0f;

  for (int i = 0; i < nthreads; i++) {
    threads[i].join();
    if (bestEvaluation < bestEvaluations[i]) {
      bestEvaluation = bestEvaluations[i];
      bestGuess = bestGuesses[i];
    }
  }

  return bestGuess;
}
