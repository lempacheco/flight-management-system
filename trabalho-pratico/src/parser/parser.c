#include "../../include/parser/parser.h"

// separates string
#define SEPARATOR "\",\""

char* trim_quotes_and_newlines(char* line) {
    if (!line) return NULL;

    int len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' ||
                       line[len - 1] == ' '  || line[len - 1] == '\t')) {
        line[--len] = '\0';
    }

    if (len >= 2 && line[0] == '"' && line[len - 1] == '"') {
        line[len - 1] = '\0';
        line++;
    }

    return line;
}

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
  line = trim_quotes_and_newlines(line);

  char* token = string_separator(&line, SEPARATOR);

  while (token != NULL && token_count < num_tokens) {
      tokens[token_count] = token;
      token_count++;

      token = string_separator(&line, SEPARATOR);
    }

  return token_count;
}

/* int parse_file(const char* filename, char* header, int max_tokens, char** tokens){
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
        perror("Error opening file");
        return;
    }

  char line[MAX_LINE_SIZE];
	char* tokens[max_tokens];

  // Skip headers of the file
	char* result = fgets(line, MAX_LINE_SIZE, file);
  strcpy(header, result);

  int len;
  while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
    len = strlen(result);
		if (len > 0 && (result[len - 1] == '\n' || result[len - 1] == '\r')) result[--len] = '\0';
		parse_line(line, tokens, max_tokens);

  }
 */
