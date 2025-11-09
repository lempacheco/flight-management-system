#include "../../include/validations/utils_validation.h"

/* Functions return 1 when de parameter is valid, and 0 when the parameter is invalid */

int validate_parameter_empty(char** attributes, int size_attributes) {
    if (!attributes) return 0; // empty list -> invalid

	int r=1;
    for (int i = 0; r==1 && i<size_attributes; i++) {
        const char* param = attributes[i];
        if (!param || param[0] == '\0') {
            r = 0; // param null -> invalid
        }
    }

    return r;
}

void write_to_error_file(FILE* errors_file, char** attributes, int size_attributes){
    fprintf(errors_file, "\"");
    int i;
    for (i=0; i<size_attributes-1; i++){
        fprintf(errors_file, "%s\",\"", attributes[i]);
    }
    fprintf(errors_file, "%s", attributes[i]);
    fprintf(errors_file, "\"\n");
    return;
}


