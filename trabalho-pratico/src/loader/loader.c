#include "../../include/loader/loader.h"

void load_model(const char* filename, GHashTable* ht, Model model){
    FILE* file = fopen(filename, "r");

    char line[MAX_LINE_SIZE];
	char* tokens[MAX_TOKENS];

	char* result;

	// Skip headers of the file
	fgets(line, MAX_LINE_SIZE, file);

	while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
		if (result[strlen(result) - 1] == '\n') result[strlen(result) - 1] = '\0';
		parse_line(line, tokens, MAX_TOKENS);

		if (model == AIRPORT) construct_airport(tokens, ht);
	}

	fclose(file);
}


void loader(GHashTable* airport_ht){
    //create filenames
	char airport_filename[33] = "datasets/com_erros/airports.csv\0";

	//parse files and load hashtables
	load_model(airport_filename, airport_ht, AIRPORT);
}
