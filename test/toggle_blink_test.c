#include <stdio.h>
#include <pico/stdlib.h>
#include <stdint.h>
#include <unity.h>
#include "unity_config.h"
#include "toggle_blink.h"

void setUp(void) {}

void tearDown(void) {}

void toggle_blink_true_when_not_multiple_of_11(void)                                                                                                                  
{
    TEST_ASSERT_TRUE(toggle_blink(1));
}   

void toggle_blink_false_when_multiple_of_11(void)
{
    TEST_ASSERT_FALSE(toggle_blink(11));
}   

void toggle_blink_false_at_zero(void)
{
    TEST_ASSERT_FALSE(toggle_blink(0));
}   

void toggle_blink_false_at_later_multiple_of_11(void)
{
    TEST_ASSERT_FALSE(toggle_blink(22));
}   
  
void toggle_blink_true_just_before_multiple_of_11(void)
{
    TEST_ASSERT_TRUE(toggle_blink(10));
}

int main(void)
{
    stdio_init_all();
    while (1) {
        sleep_ms(5000);
        printf("Start tests\n");
        UNITY_BEGIN();
        RUN_TEST(toggle_blink_true_when_not_multiple_of_11);
        RUN_TEST(toggle_blink_false_when_multiple_of_11);
        RUN_TEST(toggle_blink_false_at_zero);
        RUN_TEST(toggle_blink_false_at_later_multiple_of_11);
        RUN_TEST(toggle_blink_true_just_before_multiple_of_11);
        sleep_ms(5000);
        UNITY_END();
    }   
}