#include <stdio.h>
#include <pico/stdlib.h>
#include <stdint.h>
#include <unity.h>
#include "unity_config.h"
#include "toggle_case.h"

void setUp(void) {}

void tearDown(void) {}                                                                                                                                                

void toggle_case_lowercase_to_uppercase(void)
{
    TEST_ASSERT_EQUAL_CHAR('B', toggle_case('b'));
}

void toggle_case_uppercase_to_lowercase(void)
{
    TEST_ASSERT_EQUAL_CHAR('b', toggle_case('B'));
}

void toggle_case_non_letter_unchanged(void)
{
    TEST_ASSERT_EQUAL_CHAR('5', toggle_case('5'));
}

void toggle_case_range_edges_flip(void)
{
    TEST_ASSERT_EQUAL_CHAR('A', toggle_case('a'));
    TEST_ASSERT_EQUAL_CHAR('Z', toggle_case('z'));
    TEST_ASSERT_EQUAL_CHAR('a', toggle_case('A'));
    TEST_ASSERT_EQUAL_CHAR('z', toggle_case('Z'));
}   

void toggle_case_just_outside_ranges_unchanged(void)
{
    TEST_ASSERT_EQUAL_CHAR('@', toggle_case('@'));
    TEST_ASSERT_EQUAL_CHAR('[', toggle_case('['));
    TEST_ASSERT_EQUAL_CHAR('`', toggle_case('`'));
    TEST_ASSERT_EQUAL_CHAR('{', toggle_case('{'));
}

int main(void)
{
    stdio_init_all();                                                                                                                                                 
    while (1) {
        sleep_ms(5000); // Give time for TTY to attach.
        printf("Start tests\n");
        UNITY_BEGIN();
        RUN_TEST(toggle_case_lowercase_to_uppercase);
        RUN_TEST(toggle_case_uppercase_to_lowercase);
        RUN_TEST(toggle_case_non_letter_unchanged);
        RUN_TEST(toggle_case_range_edges_flip);
        RUN_TEST(toggle_case_just_outside_ranges_unchanged);
        sleep_ms(5000);
        UNITY_END();
    }
}
