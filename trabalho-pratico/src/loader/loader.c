#include "../../include/loader/loader.h"

typedef struct hashTables {
	GHashTable* airport_ht;
} HashTables;

char* create_filename(const char* data_folder, const char* name){

	int l1 = strlen(data_folder);
	int l2 = strlen(name);

	char* filename = malloc(sizeof(char) * (l1+l2+1));

	strcpy(filename, data_folder);
	strcpy(filename+l1, name);

	//filename[l1+l2] = '\0';

	return filename;
}


HashTables* create_hash_tables(void){
    HashTables* hts = malloc(sizeof (struct hashTables));
    hts->airport_ht = airport_ht_new();   // <- inicializa aqui
    return hts;
}

void destroy_hash_tables(HashTables* hts){
	g_hash_table_destroy(hts->airport_ht);

	free(hts);
}

GHashTable* get_airport_hashTable(HashTables* hts){
	return hts->airport_ht;
}


void load_model(const char* filename, const char* errors_filename, GHashTable* ht, Model model){
    FILE* file = fopen(filename, "r");
    FILE* errors_file = fopen(errors_filename, "w");

	int max_tokens;

	if (model == AIRPORT) max_tokens = MAX_TOKENS_AIRPORTS;
	if (model == AIRCRAFT) max_tokens = MAX_TOKENS_AIRCRAFTS;
	if (model == PASSENGER) max_tokens = MAX_TOKENS_PASSENGERS;
	if (model == FLIGHT) max_tokens = MAX_TOKENS_FLIGHTS;
	if (model == RESERVATION) max_tokens = MAX_TOKENS_RESERVATIONS;

    char line[MAX_LINE_SIZE];
	char* tokens[max_tokens];

	// Skip headers of the file
	char* result = fgets(line, MAX_LINE_SIZE, file);

	// Parse file
	while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
		if (result[strlen(result) - 1] == '\n') result[strlen(result) - 1] = '\0';
		parse_line(line, tokens, max_tokens);

		if (model == AIRPORT) construct_airport(tokens, ht, errors_file, max_tokens);
		//if (model == PASSENGER) construct_passenger(tokens, ht, errors_file, MAX_TOKENS);
	}

	fclose(errors_file);
	fclose(file);
}

void loader(HashTables* hts){
    //create filenames
	char* airport_filename = create_filename(DATASET_WITHOUT_ERRORS_FOLDER_PATH, "airports.csv");
	//char passenger_filemane[] = create_filename(DATASET_WITHOUT_ERRORS_FOLDER_PATH, "passenger.csv");

	//create errors filenames
	char* airport_errors_filename = create_filename(RESULTS_FOLDER_PATH, "airport_errors.csv");
	//initialize errors files headers

	//parse files and load hashtables
	load_model(airport_filename, airport_errors_filename, hts->airport_ht, AIRPORT);

	free(airport_filename);
	free(airport_errors_filename);
}

