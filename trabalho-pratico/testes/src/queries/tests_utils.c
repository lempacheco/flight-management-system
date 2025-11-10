#include "../../include/queries/tests_utils.h"

int compare_files(char filename1[], char filename2[]){
    int r=1;
    FILE* f1 = fopen(filename1, "r");
    FILE* f2 = fopen(filename2, "r");
    if (!f1 || !f2) return -1;

    char line1[16000], line2[16000];
    char *result1 = NULL, *result2 = NULL;
    while(r){
        result1 = fgets(line1, 16000, f1);
        result2 = fgets(line2, 16000, f2);
        if ((!result1 || !result2) || strcmp(line1, line2)) r=0;
    }

    if (result1 == NULL)
        if (result2 != NULL) return 0;
        else return 1;
    else return 0;
}

void run_commands(char** argv){
    int len_program = strlen(argv[0]);
    int len_datasets = strlen(argv[1]);
    int len_input = strlen(argv[3]);

    char** args_batch = malloc(3*sizeof(char*));

    args_batch[0] = malloc(len_program+1);
    strncpy(args_batch[0], argv[0], len_program);
    args_batch[0][len_program] = '\0';

    args_batch[1] = malloc(len_datasets+1);
    strncpy(args_batch[1], argv[1], len_datasets);
    args_batch[1][len_datasets] = '\0';

    args_batch[2] = malloc(len_input+1);
    strncpy(args_batch[2], argv[3], len_input);
    args_batch[2][len_input] = '\0';

    batch(args_batch);

    free(args_batch[0]);
    free(args_batch[1]);
    free(args_batch[2]);
    free(args_batch);
}
