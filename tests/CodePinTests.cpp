#include <cstdint>
#include <gtest/gtest.h>
#include "Code.hpp"

struct CodePinTestCase {
  Code code;
  Code other;
  uint8_t expectedBlack;
  uint8_t expectedWhite;
};

class CodePinTests : public ::testing::TestWithParam<CodePinTestCase> {
};

TEST(CodePinTests, FiveBlackWhenIdentical) {
    Code code({0,1,2,3,4});

    EXPECT_EQ(code.getPins(code).black, 5);
    EXPECT_EQ(code.getPins(code).white, 0);
}

INSTANTIATE_TEST_SUITE_P(
    CalculatePins,
    CodePinTests,
    ::testing::Values(
      CodePinTestCase{Code({0,0,0,0,0}), Code({0,0,0,0,0}), 5, 0},
      CodePinTestCase{Code({1,0,0,0,0}), Code({0,1,0,0,0}), 3, 2},
      CodePinTestCase{Code({6,6,5,5,5}), Code({5,5,5,6,1}), 1, 3},
      CodePinTestCase{Code({6,2,5,5,5}), Code({5,2,5,6,1}), 2, 2},
      CodePinTestCase{Code({1,0,0,0,0}), Code({2,2,2,2,2}), 0, 0}
    )
);

TEST_P(CodePinTests, CalculatePins) {
  const auto& param = GetParam();
  Code code = param.code;
  Code other = param.other;
  Pins actualPins = code.getPins(other);

  EXPECT_EQ(actualPins.black, param.expectedBlack);
  EXPECT_EQ(actualPins.white, param.expectedWhite);
}
