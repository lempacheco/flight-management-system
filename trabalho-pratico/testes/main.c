#include "include/command_runner.h"
#include "include/test_runner.h"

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

    test_queries(NUMBER_OF_CMDS_PER_QUERY*6, "resultados", argv[2]);

    return 0;
}
