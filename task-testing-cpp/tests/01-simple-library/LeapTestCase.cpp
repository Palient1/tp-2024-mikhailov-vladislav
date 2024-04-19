//
// Created by akhtyamovpavel on 5/1/20.
//

#include "LeapTestCase.h"

#include <Functions.h>

TEST(LeapTestCase, Year_Out_OfRange) {
  ASSERT_THROW(GetMonthDays(0, 2), std::invalid_argument);
}

TEST(LeapTestCase, Month_Out_Of_Range) {
ASSERT_THROW(GetMonthDays(2, 0), std::out_of_range);
}

TEST(LeapTestCase, Year_1930) {
ASSERT_EQ(GetMonthDays(1930, 1), 30);
}

TEST(LeapTestCase, Leap_2) {
ASSERT_EQ(GetMonthDays(2024, 2), 29);
}

TEST(LeapTestCase, Non_Leap_2) {
ASSERT_EQ(GetMonthDays(2023, 2), 28);
}

TEST(LeapTestCase, 30_Day_Month) {
ASSERT_EQ(GetMonthDays(2023, 4), 30);
}

TEST(LeapTestCase, 31_Day_Month) {
ASSERT_EQ(GetMonthDays(2023, 3), 31);
}

TEST(LeapTestCase, Year_Div4_Div100_Div400) {
ASSERT_TRUE(IsLeap(400));
}

TEST(LeapTestCase, Year_Div4_Div100_Non_Div400) {
ASSERT_FALSE(IsLeap(600));
}
