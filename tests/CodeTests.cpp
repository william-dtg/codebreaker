#include <gtest/gtest.h>
#include "Code.hpp"

TEST(CodeTests, FiveBlackWhenIdentical) {
    Code code({0,1,2,3,4});

    EXPECT_EQ(code.getPins(code).black, 5);
    EXPECT_EQ(code.getPins(code).white, 0);
}
