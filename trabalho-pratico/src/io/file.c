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

    fclose(f1);
    fclose(f2);

    if (result1 == NULL)
        if (result2 != NULL) return 0;
        else return 1;
    else return 0;
}
