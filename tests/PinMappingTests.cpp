#include "gtest/gtest.h"
#include <array>
#include <gtest/gtest.h>
#include "Code.hpp"

TEST(PinMappingTests, Bijective) {
  std::array<bool, 21> hits = {false};

  Pins currentPin;

  while (currentPin.black + currentPin.white <= 5) {
    // Check for a hash collision (one to one)
    EXPECT_FALSE(hits.at(Code::getPinsBucket(currentPin)));
    hits.at(Code::getPinsBucket(currentPin)) = true;
    currentPin.white++;
    if (currentPin.white + currentPin.black > 5) {
      currentPin.white = 0;
      currentPin.black++;
    }
  }

  // Check all output space is used (onto)
  for (int i = 0; i < 21; i++) {
    EXPECT_TRUE(hits.at(i));
  }
}
