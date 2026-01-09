#include "../include/test_runner.h"

#include <string.h>
#include "../../testes/include/command_runner.h"
#include "../../testes/include/test_output.h"
#include "../../include/modes/batch.h"
#include "../../include/io/file.h"

void test_queries(int number_of_cmds, char* actual_directory_path, char* expected_directory_path){
    int i, count_passed=0, count_failed=0, r=1, passed;

    for (i=1; r && i<=number_of_cmds; i++){
        char* actual_file_path = create_results_file_path(actual_directory_path, i);
        char* expected_file_path = create_results_file_path(expected_directory_path, i);

        passed = compare_files(actual_file_path, expected_file_path);

        if(passed == 1){
            count_passed++;
        }else if (passed == 0){
            count_failed++;
        }

        print_test_queries(i, passed, count_passed, count_failed, NUMBER_OF_CMDS_PER_QUERY);

        if (i==NUMBER_OF_CMDS_PER_QUERY || i == NUMBER_OF_CMDS_PER_QUERY*2 || i==NUMBER_OF_CMDS_PER_QUERY*3 || i== NUMBER_OF_CMDS_PER_QUERY*4 || i== NUMBER_OF_CMDS_PER_QUERY*5 || i== NUMBER_OF_CMDS_PER_QUERY*6){
            count_failed = 0;
            count_passed = 0;
        }

        free(actual_file_path);
        free(expected_file_path);
    }
}
