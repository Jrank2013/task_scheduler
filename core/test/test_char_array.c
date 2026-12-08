#include <unity.h>
#include <stdlib.h>
#include <strings.h>

#include "core.h"


void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

static void test_init_should_return_empty_array(void) {
    const struct CharArray *array = CharArray_Init();
    TEST_ASSERT_EQUAL(array->capacity, 50);
    TEST_ASSERT_EQUAL(array->length, 0);
    TEST_ASSERT_NOT_EQUAL(array->data, NULL);
}

static void test_push_should_grow_when_at_capacity(void) {
    struct CharArray *array = CharArray_Init();
    for (int i = 0; i < 52; ++i) {
        char *out = calloc(10, sizeof(char *));
        sprintf(out, "%d", i);
        CharArray_Push(array, out);
    }

    TEST_ASSERT_EQUAL(array->capacity, 100);
}

static void test_push_should_add_items_to_array(void) {
    struct CharArray *array = CharArray_Init();
    for (int i = 0; i < 52; ++i) {
        char *out = calloc(10, sizeof(char *));
        sprintf(out, "%d", i);
        CharArray_Push(array, out);
    }

    for (int i = 0; i < 52; ++i) {
        char *expected = calloc(10, sizeof(char *));
        sprintf(expected, "%d", i);
        char *actual = calloc(10, sizeof(char *));
        CharArray_At(array, i, &actual);
        TEST_ASSERT_EQUAL(*expected, *actual);
    }
}

// not needed when using generate_test_runner.rb
int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_init_should_return_empty_array);
    RUN_TEST(test_push_should_grow_when_at_capacity);
    RUN_TEST(test_push_should_add_items_to_array);
    return UNITY_END();
}
