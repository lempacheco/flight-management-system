#include "../include/test_runner.h"

#include <string.h>
#include <stdlib.h>

#include "../../include/io/file.h"

#define NUMBER_OF_CMDS_PER_QUERY 50

typedef struct failError{
    char* expected;
    char* actual;
    int n_command;
}FailError;

typedef struct testDataByQuery{
    int n_pass;
    int n_fail;
    int n_error;
    FailError fails_errors[300];
    int fails_errors_size;
}TestDataByQuery;

typedef struct testData{
    TestDataByQuery** test_data_queries;
}TestData;

TestDataByQuery** get_test_data_queries(TestData* test_data){
    return test_data->test_data_queries;
}

TestDataByQuery* get_test_data_by_query(TestDataByQuery** test_data_queries, int index_query){
    return test_data_queries[index_query];
}

int get_test_data_n_pass(TestDataByQuery* test_data){
    return test_data->n_pass;
}

int get_test_data_n_fail(TestDataByQuery* test_data){
    return test_data->n_fail;
}

int get_test_data_n_error(TestDataByQuery* test_data){
    return test_data->n_error;
}

FailError* get_test_data_fails_errors(TestDataByQuery* test_data){
    return test_data->fails_errors;
}

int get_test_data_fails_errors_size(TestDataByQuery* test_data){
    return test_data->fails_errors_size;
}

char* get_fail_error_actual(FailError* fails_errors){
    return fails_errors->actual;
}

char* get_fail_error_expected(FailError* fails_errors){
    return fails_errors->expected;
}

int get_fail_error_n_command(FailError* fails_errors){
    return fails_errors->n_command;
}


FailError* get_test_data_fail_error_by_index(TestDataByQuery* test_data, int index) {
    return &test_data->fails_errors[index];
}

void destroy_test_data(TestData* test_data, int number_of_queries) {
    if (!test_data) return;

    TestDataByQuery** queries = test_data->test_data_queries;

    for (int i = 0; i < number_of_queries; i++) {
        TestDataByQuery* q = queries[i];
        if (q){
            for (int j = 0; j < q->fails_errors_size; j++) {
                free(q->fails_errors[j].actual);
                free(q->fails_errors[j].expected);
            }
    
            free(q);
        }
    }

    free(queries);
    free(test_data);
}

TestData* test_queries(int number_of_queries, char* actual_directory_path, char* expected_directory_path){
    int i, j, r=1, passed;

    TestData* test_data = malloc(sizeof(TestData));
    test_data->test_data_queries = malloc(sizeof(TestDataByQuery*) * number_of_queries);
    char** actual = malloc(sizeof(char*));
    *actual = malloc(16384);
    char** expected = malloc(sizeof(char*));
    *expected = malloc(16384);

    TestDataByQuery** test_data_queries = test_data->test_data_queries;
    for (i=0; i<number_of_queries; i++){
        test_data_queries[i] = malloc(sizeof(TestDataByQuery));
        test_data_queries[i]->n_pass = test_data_queries[i]->n_fail = test_data_queries[i]->n_error = 0;
        test_data_queries[i]->fails_errors_size = 0;
    }

    int n_command = 1;
    for (i=0; r && i<number_of_queries; i++){
        for (j=0; r && j<NUMBER_OF_CMDS_PER_QUERY; j++){
            char* actual_file_path = create_results_file_path(actual_directory_path, n_command);
            char* expected_file_path = create_results_file_path(expected_directory_path, n_command);

            passed = compare_files(actual_file_path, expected_file_path, actual, expected);

            if(passed == 1){
                test_data_queries[i]->n_pass++;
            }else if (passed == 0){
                test_data_queries[i]->n_fail++;
                int idx = test_data_queries[i]->fails_errors_size;
                test_data_queries[i]->fails_errors[idx].actual = strdup(*actual);
                test_data_queries[i]->fails_errors[idx].expected = strdup(*expected);
                test_data_queries[i]->fails_errors[idx].n_command = n_command;
                test_data_queries[i]->fails_errors_size++;
            }else{
                test_data_queries[i]->n_error++;
                int idx = test_data_queries[i]->fails_errors_size;
                test_data_queries[i]->fails_errors[idx].actual = NULL;
                test_data_queries[i]->fails_errors[idx].expected = NULL;
                test_data_queries[i]->fails_errors[idx].n_command = n_command;
                test_data_queries[i]->fails_errors_size++;
            }

            free(actual_file_path);
            free(expected_file_path);
            n_command++;
        }
    }
    
    free(*expected);
    free(expected);
    free(*actual);
    free(actual);
    return test_data;
}