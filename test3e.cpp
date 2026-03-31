#include "Date.h"
#include "Triad.h"
#include <gtest/gtest.h>

// --- Тести для класу Triad ---

TEST(TriadTest, DefaultConstructor) {
  Triad t;
  EXPECT_EQ(t.getFirst(), 0);
  EXPECT_EQ(t.getSecond(), 0);
  EXPECT_EQ(t.getThird(), 0);
}

TEST(TriadTest, ParameterizedConstructor) {
  Triad t(10, 20, 30);
  EXPECT_EQ(t.getFirst(), 10);
  EXPECT_EQ(t.getSecond(), 20);
  EXPECT_EQ(t.getThird(), 30);
}

TEST(TriadTest, ComparisonOperators) {
  Triad t1(1, 2, 3);
  Triad t2(1, 2, 4);
  Triad t3(1, 2, 3);

  EXPECT_TRUE(t1 < t2);
  EXPECT_TRUE(t1 <= t3);
  EXPECT_TRUE(t1 == t3);
  EXPECT_TRUE(t1 != t2);
  EXPECT_TRUE(t2 > t1);
  EXPECT_TRUE(t2 >= t1);
}

TEST(TriadTest, IncrementOperations) {
  Triad t(1, 1, 1);
  ++t; // Префіксний інкремент збільшує всі три поля
  EXPECT_EQ(t.getFirst(), 2);
  EXPECT_EQ(t.getSecond(), 2);
  EXPECT_EQ(t.getThird(), 2);

  t++; // Постфіксний інкремент
  EXPECT_EQ(t.getFirst(), 3);
}

// --- Тести для класу Date ---

TEST(DateTest, LeapYearValidation) {
  // Тепер метод public, тому звертаємось прямо
  EXPECT_TRUE(Date::isLeapYear(2000));
  EXPECT_TRUE(Date::isLeapYear(2024));
  EXPECT_FALSE(Date::isLeapYear(1900));
  EXPECT_FALSE(Date::isLeapYear(2023));
}

TEST(DateTest, DateInitialization) {
  Date d(2026, 3, 31);
  EXPECT_EQ(d.getYear(), 2026);
  EXPECT_EQ(d.getMonth(), 3);
  EXPECT_EQ(d.getDay(), 31);
}

TEST(DateTest, ComparisonOperators) {
  Date d1(2026, 1, 1);
  Date d2(2026, 1, 2);
  Date d3(2025, 12, 31);

  EXPECT_TRUE(d1 < d2);
  EXPECT_TRUE(d1 > d3);
  EXPECT_TRUE(d1 <= d1);
  EXPECT_TRUE(d2 >= d1);
  EXPECT_TRUE(d1 != d2);

  Date d1_copy(2026, 1, 1);
  EXPECT_TRUE(d1 == d1_copy);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}