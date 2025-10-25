#include "../../include/loader/loader.h"

void load_model(const char* filename, const char* errors_filename, GHashTable* ht, Model model){
    FILE* file = fopen(filename, "r");
    FILE* errors_file = fopen(errors_filename, "w");

    char line[MAX_LINE_SIZE];
	char* tokens[MAX_TOKENS];

	char* result;

	// Skip headers of the file
	fgets(line, MAX_LINE_SIZE, file);

	while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
		if (result[strlen(result) - 1] == '\n') result[strlen(result) - 1] = '\0';
		parse_line(line, tokens, MAX_TOKENS);

		if (model == AIRPORT) construct_airport(tokens, ht, errors_file, MAX_TOKENS);
	}

	fclose(errors_file);
	fclose(file);
}


void loader(GHashTable* airport_ht){
    //create filenames
	char airport_filename[] = "datasets/com_erros/airports.csv";

	//create errors filenames
	char airport_errors_filename[] = "resultados/airports_errors.csv";
	//initialize errors files headers

	//parse files and load hashtables
	load_model(airport_filename, airport_errors_filename, airport_ht, AIRPORT);
}
