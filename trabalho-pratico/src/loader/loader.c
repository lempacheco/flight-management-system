#include "../../include/loader/loader.h"
#include "glib.h"

typedef struct hashTables {
	GHashTable* airport_ht;
	GHashTable* aircraft_ht;
	GHashTable* passenger_ht;
	GHashTable* reservation_ht;
	GHashTable* flight_ht;
	GHashTable* flight_q3_ht;
} HashTables;

char* create_filename(const char* data_folder, const char* name){

	int l1 = strlen(data_folder);
	int l2 = strlen(name);

	char* filename = malloc(sizeof(char) * (l1+l2+1));

	strcpy(filename, data_folder);
	strcpy(filename+l1, name);

	filename[l1+l2] = '\0';

	return filename;
}

HashTables* create_hash_tables(){
	HashTables* hts = malloc(sizeof(struct hashTables));

	GHashTable* airport_ht = airport_ht_new();
	GHashTable* flight_ht = flight_ht_new();

	hts->airport_ht = airport_ht;
	hts->flight_ht = flight_ht;

	return hts;
}

void destroy_hash_tables(HashTables* hts){
	g_hash_table_destroy(hts->airport_ht);
	g_hash_table_destroy(hts->flight_ht);

	free(hts);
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
		//if (model == AIRCRAFT) construct_aircraft(tokens, ht, errors_file, max_tokens);
		//if (model == PASSENGER) construct_passenger(tokens, ht, errors_file, max_tokens);
		//if (model == RESERVATION) construct_reservation(tokens, ht, errors_file, max_tokens);
		if (model == FLIGHT) construct_flight(tokens, ht, errors_file, max_tokens);
	}

	fclose(errors_file);
	fclose(file);
}

void loader(HashTables* hts){
    //create filenames
    printf("\tCreating filenames...");
    char* aircraft_filename = create_filename(DATASET_WITH_ERRORS_FOLDER_PATH, "aircrafts.csv");
	char* airport_filename = create_filename(DATASET_WITHOUT_ERRORS_FOLDER_PATH, "airports.csv");
	char* flight_filename = create_filename(DATASET_WITH_ERRORS_FOLDER_PATH, "flights.csv");
	char* passenger_filename = create_filename(DATASET_WITH_ERRORS_FOLDER_PATH, "passengers.csv");
	char* reservation_filename = create_filename(DATASET_WITH_ERRORS_FOLDER_PATH, "reservations.csv");

	//create errors filenames
	printf("Completed\n\tCreating errors filenames...");
	char* aircraft_errors_filename = create_filename(RESULTS_FOLDER_PATH, "aircraft_errors.csv");
	char* airport_errors_filename = create_filename(RESULTS_FOLDER_PATH, "airport_errors.csv");
	char* flight_errors_filename = create_filename(RESULTS_FOLDER_PATH, "flight_errors.csv");
	char* passenger_errors_filename = create_filename(RESULTS_FOLDER_PATH, "passenger_errors.csv");
	char* reservation_errors_filename = create_filename(RESULTS_FOLDER_PATH, "reservation_errors.csv");
	//initialize errors files headers

	//parse files and load hashtables
	printf("Completed\n\tParsing models...\n");
	printf("\tAircraft...");
	load_model(aircraft_filename, aircraft_errors_filename, hts->aircraft_ht, AIRCRAFT);
	printf("Completed\n\t\tAirport...");
	load_model(airport_filename, airport_errors_filename, hts->airport_ht, AIRPORT);
	printf("Completed\n\t\tFlight...");
	load_model(flight_filename, flight_errors_filename, hts->flight_ht, FLIGHT);
	printf("Completed\n\t\tPassenger...");
	load_model(passenger_filename, passenger_errors_filename, hts->passenger_ht, PASSENGER);
	printf("Completed\n\t\tReservation...");
	load_model(reservation_filename, reservation_errors_filename, hts->reservation_ht, RESERVATION);
	printf("Completed\n");

	printf("\tFreeing filenames...");
	free(airport_filename);
	free(airport_errors_filename);
	free(aircraft_filename);
	free(aircraft_errors_filename);
	free(flight_filename);
	free(flight_errors_filename);
	free(passenger_filename);
	free(passenger_errors_filename);
	free(reservation_filename);
	free(reservation_errors_filename);
	printf("Completed\n");
}

GHashTable* get_flight_ht(HashTables* hts){
    return hts->flight_ht;
}

GHashTable* get_airport_ht(HashTables* hts){
    return hts->airport_ht;
}
