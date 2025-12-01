#include "../../include/queries/tests_queries.h"

void test_queries(int number_of_cmds, char* results_path, char* expected_path){
    int i, count_passed=0, count_failed=0, r=1, passed;
    char *filepath_results = NULL, *filepath_expected = NULL;

    for (i=1; r && i<=number_of_cmds; i++){

        char *filename_results = create_filename_results(results_path, i);
        char *filename_expected = create_filename_results(expected_path, i);

        if (!filename_results || !filename_expected) {
            printf("\tCommand %d: failed to create filename\n", i);
            r=0;
        }
        if(r==0){
            strlcpy(filepath_results, create_filename_results(results_path, i), PATH_MAX);
            strlcpy(filepath_expected, create_filename_results(expected_path, i), PATH_MAX);
        }
        passed = compare_files(filename_results, filename_expected);

        if(passed == 1){
            count_passed++;
        }else if (passed == 0){
            count_failed++;
        }

        print_test_queries(i, passed, count_passed, count_failed, NUMBER_OF_CMDS_PER_QUERY);

        if (i==NUMBER_OF_CMDS_PER_QUERY || i == NUMBER_OF_CMDS_PER_QUERY*2 || i==NUMBER_OF_CMDS_PER_QUERY*3){
            count_failed = 0;
            count_passed = 0;
        }
    }
}
