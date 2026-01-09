#include "include/command_runner.h"
#include "include/test_runner.h"
#include "include/test_output.h"

int main(int argc, char** argv){
    if (argc != 4){
        printf("Wrong number of arguments\nExiting...\n");
        return 1;
    }

    if (!argv[0] || !argv[1] || !argv[2] || !argv[3]){
        printf("Bad arguments\nExiting...\n");
        return 1;
    }

    run_commands(argv);

    TestData* test_data = test_queries(6, "resultados", argv[2]);

    print_test_queries(test_data, 6);

    return 0;
}