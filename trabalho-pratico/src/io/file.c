#include "../../include/io/file.h"
#include <stdlib.h>
#include <string.h>

FILE* open_file(const char* path, const char* mode) {
    FILE* file = fopen(path, mode);
    if (!file) {
        printf("Couldn't open file %s, exiting...\n", path);
        exit(1);
    }
  return file;
}


int validate_dataset_path(const char *path, const char** dataset_names){
    char fullpath[255];

    for (int i = 0; i<5; i++) {
        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, dataset_names[i]);

        FILE *f = fopen(fullpath, "r");
        if (!f) {
            fprintf(stderr, "Missing dataset file: %s\n", fullpath);
            return 0;
        }
        fclose(f);
    }

    return 1;
}

void write_to_errors_file(FILE* errors_file, char** attributes, int size_attributes){
    fprintf(errors_file, "\"");
    int i;
    for (i=0; i<size_attributes-1; i++){
        fprintf(errors_file, "%s\",\"", attributes[i]);
    }
    fprintf(errors_file, "%s", attributes[i]);
    fprintf(errors_file, "\"\n");
    return;
}

char* create_file_path(const char* directory_path, const char* filename){
	if (!directory_path || !filename) return NULL;
	int l1 = strlen(directory_path);
	int l2 = strlen(filename);

	char* path = malloc(sizeof(char) * (l1+l2+1));

	snprintf(path, l1+l2+1, "%s%s", directory_path, filename);

	return path;
}

char* create_results_file_path(const char* directory_path, int n_command){
	 char* result = malloc(255);
	 snprintf(result, 255, "%s/command%d_output.txt", directory_path, n_command);
	 return result;
}

int compare_files(char filename1[], char filename2[],
                  char** expected, char** actual)
{
    FILE* f1 = fopen(filename1, "r");
    FILE* f2 = fopen(filename2, "r");
    if (!f1 || !f2) return -1;

    char line1[16384], line2[16384];

    while (1) {
        char* r1 = fgets(line1, sizeof(line1), f1);
        char* r2 = fgets(line2, sizeof(line2), f2);

        if (!r1 && !r2) {
            // both ended → files identical
            fclose(f1);
            fclose(f2);
            return 1;
        }

        if (!r1 || !r2 || strcmp(line1, line2) != 0) {
            // mismatch
            if (r1) snprintf(*actual,   16384, "%s", line1);
            else    snprintf(*actual,   16384, "<EOF>");

            if (r2) snprintf(*expected, 16384, "%s", line2);
            else    snprintf(*expected, 16384, "<EOF>");

            fclose(f1);
            fclose(f2);
            return 0;
        }
    }
}