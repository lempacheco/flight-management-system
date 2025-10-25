#include "../../include/parser/parser.h"

// separates string
#define SEPARATOR "\",\""

char* string_separator(char** line, const char* separator) {
  if (*line == NULL) {
    return NULL;
  }

  char* start = *line;
  char* end = strstr(start, separator);

  if (end != NULL) {
    *end = '\0';
    *line = end + strlen(separator);
  } else {
    *line = NULL;
  }

  return start;
}

int parse_line(char* line, char* tokens[], int num_tokens) {
    int token_count = 0;

  // remove as aspas da ponta
    int len = strlen(line);
    if(len>0 && line[0]=='\"' && line[len-1] == '\"'){
        line[len-1] = '\0';
        line+=1;
    }

    char* token = string_separator(&line, SEPARATOR);

    while (token != NULL && token_count < num_tokens) {
        tokens[token_count] = token;
        token_count++;

        token = string_separator(&line, SEPARATOR);
    }

    return token_count;
}
