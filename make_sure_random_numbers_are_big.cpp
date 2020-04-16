#include <gtest/gtest.h>
#include <cstdlib>
#include <ctime>

TEST(Big, Bigggggg) {
    std::srand(std::time(nullptr));

    int random_variable = std::rand();
    EXPECT_GT(random_variable, 2 * (RAND_MAX / 3));
}
