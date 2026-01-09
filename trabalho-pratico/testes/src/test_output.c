#include "../include/test_output.h"

#include <stdio.h>

void print_test_queries(TestData* test_data, int n_queries){
    int i, j;
    TestDataByQuery** test_data_queries = get_test_data_queries(test_data);

    TestDataByQuery** queries = get_test_data_queries(test_data);

    for (i=0; i<n_queries; i++) {
        int n_fails_errors = get_test_data_fails_errors_size(queries[i]);

        for (int j = 0; j < n_fails_errors; j++) {
            FailError* fe = get_test_data_fail_error_by_index(queries[i], j);
            char* expected = get_fail_error_expected(fe);
            char* actual = get_fail_error_actual(fe);
            int n_command = get_fail_error_n_command(fe);
            if (expected == NULL && actual == NULL){
                printf("------------------------------------------------\n");
                printf("In command %d: error opening file.\n", n_command);

            }else{
                printf("------------------------------------------------\n");
                printf("In command %d:\n", n_command);
                printf("EXPECTED: %s\n", expected);
                printf("ACTUAL: %s\n", actual);
            }
        }
    }

    //headers of table
    printf("+--------+----+----+----+----+----+----+-------+\n");
    printf("|        |");
    for (i=0; i<n_queries; i++){
        printf(" Q%d |", i+1);
    }
    printf(" TOTAL |\n");

    printf("+--------+----+----+----+----+----+----+-------+\n");

    //info of table
    int total_pass = 0;
    int total_fail = 0;
    int total_error = 0;
    int n;


        printf("| PASS   |");
        for (j=0; j<n_queries; j++){
            n = get_test_data_n_pass(get_test_data_by_query(test_data_queries, j));
            printf(" %2d |", n);
            total_pass += n;
        }
        printf(" %5d |\n", total_pass);



        printf("| FAIL   |");
        for (j=0; j<n_queries; j++){
            n = get_test_data_n_fail(get_test_data_by_query(test_data_queries, j));
            printf(" %2d |", n);
            total_fail += n;
        }
        printf(" %5d |\n", total_fail);



        printf("| ERROR  |");
        for (j=0; j<n_queries; j++){
            n = get_test_data_n_error(get_test_data_by_query(test_data_queries, j));
            printf(" %2d |", n);
            total_error += n;
        }
        printf(" %5d |\n", total_error);


    printf("+--------+----+----+----+----+----+----+-------+\n");
}