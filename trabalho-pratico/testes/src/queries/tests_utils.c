#include "../../include/queries/tests_utils.h"
#include <stdio.h>

void run_commands(char** argv){
    int len_program = strlen(argv[0]);
    int len_datasets = strlen(argv[1]);
    int len_input = strlen(argv[3]);

    char** args_batch = malloc(3*sizeof(char*));

    args_batch[0] = malloc(len_program+1);
    snprintf(args_batch[0], len_program+1, "%s", argv[0]);

    args_batch[1] = malloc(len_datasets+1);
    snprintf(args_batch[1], len_datasets+1, "%s", argv[1]);

    args_batch[2] = malloc(len_input+1);
    snprintf(args_batch[2], len_input+1, "%s", argv[3]);

    batch(args_batch);

    free(args_batch[0]);
    free(args_batch[1]);
    free(args_batch[2]);
    free(args_batch);
}
