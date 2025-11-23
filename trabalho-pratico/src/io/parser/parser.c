#include "../../../include/io/parser/parser.h"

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

void parse_model(const char* datasets_directory,
                 const char* results_directory,
                 const char* dataset_filename,
                 const char* errors_filename,
                 int max_line_size,
                 int n_tokens,
                 void* (*get_manager)(Database*),
                 void* (*create_model)(char**, int),
                 void (*add_model)(void*,void*),
                 Database* db){
    int len;

    //create filenames and open files
    char* dataset_path = create_path(datasets_directory, dataset_filename);
    char* errors_path = create_path(results_directory, dataset_filename);

    FILE* dataset_file = open_file(dataset_path, "r");
    FILE* errors_file = open_file(errors_path, "w");

    char line[max_line_size];
	char* tokens[n_tokens];

	//skip headers of the file
	char* result = fgets(line, max_line_size, dataset_file);
	fprintf(errors_file, "%s", result);

	//parse file
	while ((result = fgets(line, max_line_size, dataset_file))) {
	    len = strlen(result);
		if (len > 0 && (result[len - 1] == '\n' || result[len - 1] == '\r')) result[--len] = '\0';
		parse_line(line, tokens, n_tokens);
		void* model = create_model(tokens, n_tokens);
		if (!model) write_to_errors_file(errors_file, tokens, n_tokens);
		else add_model(get_manager(db), model);
	}

	fclose(errors_file);
	fclose(dataset_file);
	free(dataset_path);
	free(errors_path);
}
