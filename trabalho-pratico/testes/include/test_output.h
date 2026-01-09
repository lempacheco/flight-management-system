#ifndef TEST_OUTPUT_H
#define TEST_OUTPUT_H

#include "../../testes/include/test_runner.h"

/**
 * @brief Print detailed test results and a summary table.
 *
 * This function prints:
 *  - A list of all failed or errored commands, including their command number
 *    and expected/actual output (if available).
 *  - A summary table showing the number of PASS, FAIL, and ERROR commands for
 *    each query and the overall totals.
 *
 * For error cases (e.g., file open failure), expected and actual strings are
 * NULL and a message indicating the error is printed instead.
 *
 * @param test_data  Test data object returned by test_queries().
 * @param n_queries  Number of queries that were executed.
 *
 * @note This function does not take ownership of any memory and does not free
 *       any objects. All data is treated as read-only.
 */
void print_test_queries(TestData* test_data, int n_queries);

#endif