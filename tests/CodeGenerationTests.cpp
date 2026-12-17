#include <cstdint>
#include <gtest/gtest.h>
#include <ranges>
#include <vector>
#include "Code.hpp"

TEST(CodeGenerationTests, BijectiveIndexToCode) {
  uint16_t permutations = 7 * 7 * 7 * 7 * 7;
  auto codeView = std::views::iota(0, 7 * 7 * 7 * 7 * 7) // All codes [0, 7^5)
    | std::views::transform([](int x) {
        return Code(x);
      });

  std::vector<Code> codes(codeView.begin(), codeView.end());

  EXPECT_EQ(codes.size(), permutations);

  for (int i = 0; i < permutations; i++) {
    for (int j = i + 1; j < permutations; j++) {
      EXPECT_NE(codes.at(i).getPins(codes.at(j)).black, 5);
    }
  }
}

// Ensure getIndex is a proper inverse to Code(uint16_t)
TEST(CodeGenerationTests, CodeToIndexInverse) {
  uint16_t permutations = 7 * 7 * 7 * 7 * 7;
  auto codeView = std::views::iota(0, 7 * 7 * 7 * 7 * 7) // All codes [0, 7^5)
    | std::views::transform([](int x) {
        return Code(x);
      });

  std::vector<Code> codes(codeView.begin(), codeView.end());

  EXPECT_EQ(codes.size(), permutations);

  for (int i = 0; i < permutations; i++) {
    EXPECT_EQ(codes[i].getIndex(), i);
  }
}
