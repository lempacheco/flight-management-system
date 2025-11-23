#include "../../include/io/file.h"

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

char* create_path(const char* directory, const char* filename){
	if (!directory || !filename) return NULL;
	int l1 = strlen(directory);
	int l2 = strlen(filename);

	char* path = malloc(sizeof(char) * (l1+l2+1));

	strcpy(path, directory);
	strcpy(path+l1, filename);

	return path;
}
