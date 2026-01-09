#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

/**
 * @struct FailError
 * @brief Represents a single failed or errored command.
 *
 * A FailError records the command number and the textual difference between
 * the expected and actual output. If the command resulted in an error rather
 * than a comparison failure, the strings may be NULL.
 *
 * Objects of this type are owned by a TestDataByQuery instance and must not be
 * freed by the caller.
 */
typedef struct failError FailError;

/**
 * @struct TestDataByQuery
 * @brief Aggregated test results for a single query.
 *
 * This structure stores pass/fail/error counters and a list of detailed
 * FailError records for all commands that did not pass.
 *
 * Instances are owned by a TestData object.
 */
typedef struct testDataByQuery TestDataByQuery;

/**
 * @struct TestData
 * @brief Root object holding all test results.
 *
 * A TestData object represents the results of running all queries.
 * It contains an array of TestDataByQuery objects, one per query.
 *
 * This object is created by test_queries() and must be released by the caller.
 */
typedef struct testData TestData;

/**
 * @brief Execute all queries and collect test results.
 *
 * Each query consists of NUMBER_OF_CMDS_PER_QUERY commands. Output files
 * are compared sequentially from command1.txt to commandN.txt.
 *
 * @param number_of_queries       Number of queries to run.
 * @param actual_directory_path  Directory containing actual output files.
 * @param expected_directory_path Directory containing expected output files.
 *
 * @return Pointer to a TestData structure containing all results.
 *         The caller owns this object and must free it.
 */
TestData* test_queries(int, char*, char*);

/**
 * @brief Get all query result objects.
 *
 * @param test_data TestData instance.
 * @return Array of TestDataByQuery pointers, one per query.
 */
TestDataByQuery** get_test_data_queries(TestData* test_data);

/**
 * @brief Get result data for a specific query.
 *
 * @param test_data_queries Array returned by get_test_data_queries().
 * @param index_query Index of the query (0-based).
 * @return Pointer to the TestDataByQuery structure for that query.
 */
TestDataByQuery* get_test_data_by_query(TestDataByQuery**, int);

/**
 * @brief Get number of passing commands for a query.
 */
int get_test_data_n_pass(TestDataByQuery*);

/**
 * @brief Get number of failing commands for a query.
 */
int get_test_data_n_fail(TestDataByQuery*);

/**
 * @brief Get number of error commands for a query.
 */
int get_test_data_n_error(TestDataByQuery*);

/**
 * @brief Get the array of failure/error records for a query.
 *
 * @param test_data Query result.
 * @return Pointer to an internal array of FailError records.
 */
FailError* get_test_data_fails_errors(TestDataByQuery*);

/**
 * @brief Get number of stored failure/error records for a query.
 */
int get_test_data_fails_errors_size(TestDataByQuery*);

/**
 * @brief Get a specific failure/error record by index.
 *
 * @param test_data Query result.
 * @param index Index in the failure/error list.
 * @return Pointer to the FailError record.
 */
FailError* get_test_data_fail_error_by_index(TestDataByQuery*, int);

/**
 * @brief Get the actual output string for a failed command.
 */
char* get_fail_error_actual(FailError*);

/**
 * @brief Get the expected output string for a failed command.
 */
char* get_fail_error_expected(FailError*);

/**
 * @brief Get the command number associated with a failure or error.
 */
int get_fail_error_n_command(FailError*);

/**
 * @brief Frees all memory associated with a TestData structure.
 *
* @param test_data Pointer to the TestData structure to be destroyed.
* @param number_of_queries Number of query entries stored in test_data.
*/
void destroy_test_data(TestData* test_data, int number_of_queries);


#endif