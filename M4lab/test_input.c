#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#define UNUSED(x)  (void) (x)

bool validate_double(char* input, double low, double high, double* number, char* err_msg);

void test_validate_double_when_valid(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("5.5\n", 0.0, 10.0, &number, err_msg);
    assert_true(result);
    assert_double_equal(number, 5.5, 0.001);
}

void test_validate_double_when_non_numeric(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("xyz\n", 0.0, 10.0, &number, err_msg);
    assert_false(result);
    assert_string_equal(err_msg, "Entry must be numeric. Please try again.");
}

void test_validate_double_when_extra_characters(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("7.8abc\n", 0.0, 10.0, &number, err_msg);
    assert_false(result);
    assert_string_equal(err_msg, "Entry must be a single numeric value. Please try again.");
}

void test_validate_double_when_out_of_range_high(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("15.0\n", 0.0, 10.0, &number, err_msg);
    assert_false(result);
    assert_string_equal(err_msg, "Entry must be greater than 0.00 and less than or equal to 10.00. Please try again.");
}

void test_validate_double_when_out_of_range_low(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("-2.0\n", 0.0, 10.0, &number, err_msg);
    assert_false(result);
    assert_string_equal(err_msg, "Entry must be greater than 0.00 and less than or equal to 10.00. Please try again.");
}

void test_validate_double_when_min_value(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("0.0\n", 0.0, 10.0, &number, err_msg);
    assert_true(result);
    assert_double_equal(number, 0.0, 0.001);
}

void test_validate_double_when_max_value(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("10.0\n", 0.0, 10.0, &number, err_msg);
    assert_true(result);
    assert_double_equal(number, 10.0, 0.001);
}

void test_validate_double_when_empty(void **state) {
    UNUSED(state);
    double number;
    char err_msg[100];
    bool result = validate_double("\n", 0.0, 10.0, &number, err_msg);
    assert_false(result);
    assert_string_equal(err_msg, "Entry must be numeric. Please try again.");
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_validate_double_when_valid),
        cmocka_unit_test(test_validate_double_when_non_numeric),
        cmocka_unit_test(test_validate_double_when_extra_characters),
        cmocka_unit_test(test_validate_double_when_out_of_range_high),
        cmocka_unit_test(test_validate_double_when_out_of_range_low),
        cmocka_unit_test(test_validate_double_when_min_value),
        cmocka_unit_test(test_validate_double_when_max_value),
        cmocka_unit_test(test_validate_double_when_empty),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
