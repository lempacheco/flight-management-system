#include "include/command_runner.h"
#include "include/test_runner.h"
#include "include/test_output.h"
#include "../include/io/profiler.h"

int main(int argc, char** argv){
    #ifdef TESTES
        profiler_total_start();
    #endif
    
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
    
    destroy_test_data(test_data, 6);

    #ifdef TESTES
        profiler_print_totals();
        profiler_total_end();
    #endif
    
    return 0;
}