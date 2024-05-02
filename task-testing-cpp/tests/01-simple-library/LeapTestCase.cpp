//
// Created by akhtyamovpavel on 5/1/20.
//

#include "LeapTestCase.h"

#include <Functions.h>

TEST(LeapTestCase, YearOutOfRange) {
  ASSERT_THROW(GetMonthDays(0, 2), std::invalid_argument);
}

TEST(LeapTestCase, MonthOutOfRange) {
  ASSERT_THROW(GetMonthDays(2, 0), std::out_of_range);
}

TEST(LeapTestCase, Year1930) {
  ASSERT_EQ(GetMonthDays(1930, 1), 30);
}

TEST(LeapTestCase, Leap2) {
  ASSERT_EQ(GetMonthDays(2024, 2), 29);
}

TEST(LeapTestCase, NonLeap2) {
  ASSERT_EQ(GetMonthDays(2023, 2), 28);
}

TEST(LeapTestCase, 30DayMonth) {
  ASSERT_EQ(GetMonthDays(2023, 4), 30);
}

TEST(LeapTestCase, 31DayMonth) {
  ASSERT_EQ(GetMonthDays(2023, 3), 31);
}

TEST(LeapTestCase, YearDiv4Div100Div400) {
  ASSERT_TRUE(IsLeap(400));
}

TEST(LeapTestCase, YearDiv4Div100NonDiv400) {
  ASSERT_FALSE(IsLeap(600));
}

