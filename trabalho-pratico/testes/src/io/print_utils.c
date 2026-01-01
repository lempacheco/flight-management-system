#include "../../include/io/print_utils.h"

void print_test_queries(int i, int passed, int count_passed, int count_failed, int number_of_cmds_per_query){
    if (i==1) printf("\nBEGIN QUERY 1 TESTS\n");
    if (i==number_of_cmds_per_query + 1) printf("\nBEGIN QUERY 2 TESTS\n");
    if (i==number_of_cmds_per_query*2 + 1) printf("\nBEGIN QUERY 3 TESTS\n");
    if (i==number_of_cmds_per_query*3+1) printf("\nBEGIN QUERY 4 TESTS\n");
    if (i==number_of_cmds_per_query*4+1) printf("\nBEGIN QUERY 5 TESTS\n");
    if (i==number_of_cmds_per_query*5+1) printf("\nBEGIN QUERY 6 TESTS\n");

    if(passed == -1){
        printf("\tCommand %d: ERROR\n", i);
    }else if(passed == 1){
        printf("\tCommand %d: SUCCESS\n", i);
    }else{
        printf("\tCommand %d: FAIL\n", i);
    }

    if (i==number_of_cmds_per_query || i == number_of_cmds_per_query*2 || i==number_of_cmds_per_query*3 || i==number_of_cmds_per_query*4){
        printf("\n\tSUMMARY:\n");
        printf("\t\tPassed: %d\n", count_passed);
        printf("\t\tFailed: %d\n", count_failed);
        printf("\t\tErrors: %d\n", number_of_cmds_per_query-count_failed-count_passed);
        printf("END QUERY ");
        if (i==number_of_cmds_per_query){
            printf("1");
        }else if(i==number_of_cmds_per_query*2){
            printf("2");
        }else if(i==number_of_cmds_per_query*3){
            printf("3");
        } else {
            printf("4");
        }
        printf(" TESTS\n");
    }
}
