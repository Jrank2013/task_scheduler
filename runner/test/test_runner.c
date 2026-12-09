//
// Created by Jamario Rankins on 12/8/26.
//

#include <unity.h>
#include "runner.h"
#include <strings.h>

void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

static void test_parse_program_name_should_return_correct_name(void) {
    const char* program_name = "/usr/local/bin/touch";
    // TEST_ASSERT_EQUAL("touch", parse_program_name(program_name));
    TEST_ASSERT_EQUAL_STRING("touch", parse_program_name(program_name));
}

static void test_parse_program_name_should_return_correct_name_when_not_fully_qualified(void) {
    const char* program_name = "touch";
    TEST_ASSERT_EQUAL_STRING("touch", parse_program_name(program_name));
}

// not needed when using generate_test_runner.rb
int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_parse_program_name_should_return_correct_name);
    RUN_TEST(test_parse_program_name_should_return_correct_name_when_not_fully_qualified);
    return UNITY_END();
}
