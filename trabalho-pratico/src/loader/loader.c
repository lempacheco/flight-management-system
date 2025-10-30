#include "../../include/loader/loader.h"

char* create_filename(const char* data_folder, const char* name){

	int l1 = strlen(data_folder); // number of caracters + \0
	int l2 = strlen(name);

	char* filename = malloc(sizeof(l1+l2-1));

	int i, j;
	for(i=0; i<l1; i++){
		filename[i] = data_folder[i];
	}
	for(j=0; j<l2; j++, i++){
		filename[i] = name[j];
	}

	filename[i] = '\0';

	return filename;
}



void load_model(const char* filename, const char* errors_filename, GHashTable* ht, Model model){
    FILE* file = fopen(filename, "r");
    FILE* errors_file = fopen(errors_filename, "w");

    char line[MAX_LINE_SIZE];
	char* tokens[MAX_TOKENS];

	// Skip headers of the file
	char* result = fgets(line, MAX_LINE_SIZE, file);

	// Parse file
	while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
		if (result[strlen(result) - 1] == '\n') result[strlen(result) - 1] = '\0';
		parse_line(line, tokens, MAX_TOKENS);

		if (model == AIRPORT) construct_airport(tokens, ht, errors_file, 8);
		//if (model == PASSENGER) construct_passenger(tokens, ht, errors_file, MAX_TOKENS);
	}

	fclose(errors_file);
	fclose(file);
}


void loader(GHashTable* airport_ht){
    //create filenames
	char* airport_filename = create_filename(DATASET_WITHOUT_ERRORS_FOLDER_PATH, "airports.csv");
	//char passenger_filemane[] = create_filename(DATASET_WITHOUT_ERRORS_FOLDER_PATH, "passenger.csv");

	//create errors filenames
	char* airport_errors_filename = create_filename(DATASET_WITH_ERRORS_FOLDER_PATH, "airport.csv");
	//initialize errors files headers

	//parse files and load hashtables
	load_model(airport_filename, airport_errors_filename, airport_ht, AIRPORT);

	free(airport_filename);
	free(airport_errors_filename); 
}
