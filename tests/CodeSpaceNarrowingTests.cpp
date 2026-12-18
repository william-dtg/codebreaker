#include <gtest/gtest.h>
#include "Code.hpp"
#include "Guess.hpp"
#include "GuessResult.hpp"

class CodeSpaceNarrowingTests : public ::testing::TestWithParam<GuessResult> {
};

TEST_P(CodeSpaceNarrowingTests, CodeSpaceSizeMatchesPinDistribution) {
  GuessResult guessResult = GetParam();
  Guess guess = guessResult.getGuess();
  Pins resultPins = guessResult.getResultPins();

  auto startingCodeSpace = Code::generateStartingCodeSpace();

  uint16_t pinDistributionMatches = guess.getPinDistribution(startingCodeSpace)[Code::getPinsBucket(resultPins)];
  uint16_t newCodeSpaceSize = guessResult.narrowCodeSpace(startingCodeSpace).size();

  EXPECT_EQ(pinDistributionMatches, newCodeSpaceSize);
}

INSTANTIATE_TEST_SUITE_P(
    CodeSpaceSizeMatchesPinDistribution,
    CodeSpaceNarrowingTests,
    ::testing::Values(
      GuessResult{Guess{Code({0,0,0,0,0})}, Pins{5, 0}}, // Only one possible code with 5 black pins
      GuessResult{Guess{Code({0,0,0,0,0})}, Pins{0, 1}}, // Any white pins are impossible so expect 0
      GuessResult{Guess{Code({0,1,2,3,4})}, Pins{3, 2}}, 
      GuessResult{Guess{Code({0,1,2,3,4})}, Pins{1, 2}}
    )
);
