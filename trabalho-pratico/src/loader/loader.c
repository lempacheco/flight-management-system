#include "../../include/loader/loader.h"
#include "glib.h"

typedef struct hashTables {
	GHashTable* airport_ht;
	GHashTable* passenger_ht;
	GHashTable* aircraft_ht;
	GHashTable* reservation_ht;
	GHashTable* flight_ht;
} HashTables;

char* create_filename(const char* data_folder, const char* name){

	if (!data_folder) return NULL;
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
	hts->passenger_ht = passenger_ht_new();
	hts->aircraft_ht = aircraft_ht_new();
	hts->reservation_ht = reservation_ht_new();
	hts->flight_ht = flight_ht_new();

    return hts;
}

void destroy_hash_tables(HashTables* hts){
	g_hash_table_destroy(hts->airport_ht);
	g_hash_table_destroy(hts->passenger_ht);
	g_hash_table_destroy(hts->aircraft_ht);
	g_hash_table_destroy(hts->reservation_ht);
	g_hash_table_destroy(hts->flight_ht);

	free(hts);
}

void load_model(const char* filename, const char* errors_filename, HashTables* ht, Model model){
    int len;
    FILE* file = fopen(filename, "r");
    FILE* errors_file = fopen(errors_filename, "w");

	int max_tokens;

	if (model == AIRPORT) max_tokens = MAX_TOKENS_AIRPORTS;
	else if (model == AIRCRAFT) max_tokens = MAX_TOKENS_AIRCRAFTS;
	else if (model == PASSENGER) max_tokens = MAX_TOKENS_PASSENGERS;
	else if (model == FLIGHT) max_tokens = MAX_TOKENS_FLIGHTS;
	else max_tokens = MAX_TOKENS_RESERVATIONS;

    char line[MAX_LINE_SIZE];
	char* tokens[max_tokens];

	// Skip headers of the file
	char* result = fgets(line, MAX_LINE_SIZE, file);
	fprintf(errors_file, "%s", result);

	// Parse file
	int n=0;
	while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
	    len = strlen(result);
		if (len > 0 && (result[len - 1] == '\n' || result[len - 1] == '\r')) result[--len] = '\0';
		parse_line(line, tokens, max_tokens);

		if (model == PASSENGER) construct_passenger(tokens, get_passenger_ht(ht), errors_file, max_tokens);
		if (model == AIRCRAFT) construct_aircraft(tokens, get_aircraft_ht(ht), errors_file, max_tokens);
 		if (model == RESERVATION) construct_reservation(tokens, get_reservation_ht(ht), get_passenger_ht(ht), get_flight_ht(ht), errors_file, max_tokens);
		if (model == FLIGHT) construct_flight(tokens, get_flight_ht(ht), errors_file, max_tokens);
		if (model == AIRPORT) construct_airport(tokens, get_airport_ht(ht), errors_file, max_tokens);

		n++;
		if (n > 1552170) printf("%s\n", result);
	}

	fclose(errors_file);
	fclose(file);
}

void loader(HashTables* hts, const char* path){
    //create filenames
	char* airport_filename = create_filename(path, "/airports.csv");
	char* passenger_filename = create_filename(path, "/passengers.csv");
	char* flight_filename = create_filename(path, "/flights.csv");
	char* aircraft_filename = create_filename(path, "/aircrafts.csv");
	char* reservation_filename = create_filename(path, "/reservations.csv");

	//create errors filenames
	printf("\tCreating errors filenames...");
	char* aircraft_errors_filename = create_filename(RESULTS_FOLDER_PATH, "aircraft_errors.csv");
	char* airport_errors_filename = create_filename(RESULTS_FOLDER_PATH, "airport_errors.csv");
	char* passenger_errors_filename = create_filename(RESULTS_FOLDER_PATH, "passenger_errors.csv");
	char* flight_errors_filename = create_filename(RESULTS_FOLDER_PATH, "flight_errors.csv");
	char* reservation_errors_filename = create_filename(RESULTS_FOLDER_PATH, "reservation_errors.csv");

	// firts lines

	//parse files and load hashtables
	printf("Completed\n\tParsing models...\n");
	printf("\t\tAircraft...");
	load_model(aircraft_filename, aircraft_errors_filename, hts, AIRCRAFT);
	printf("Completed\n\t\tAirport...");
	load_model(airport_filename, airport_errors_filename, hts, AIRPORT);
	printf("Completed\n\t\tPassenger...");
	load_model(passenger_filename, passenger_errors_filename, hts, PASSENGER);
	printf("Completed\n\t\tFlight...");
	load_model(flight_filename, flight_errors_filename, hts, FLIGHT);
	printf("Completed\n\t\tReservation...");
 	load_model(reservation_filename, reservation_errors_filename, hts, RESERVATION);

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

/* GETTERS */

GHashTable* get_flight_ht(HashTables* hts){
    return hts->flight_ht;
}

GHashTable* get_airport_ht(HashTables* hts){
    return hts->airport_ht;
}

GHashTable* get_passenger_ht(HashTables* hts){
	return hts->passenger_ht;
}

GHashTable* get_aircraft_ht(HashTables* hts){
	return hts->aircraft_ht;
}

GHashTable* get_reservation_ht(HashTables* hts){
	return hts->reservation_ht;
}

/* SETTERS */

void set_flight_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->flight_ht);
	hts->flight_ht=new_value;
}

void set_airport_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->airport_ht);
	hts->airport_ht=new_value;
}

void set_passenger_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->passenger_ht);
	hts->passenger_ht=new_value;
}

void set_aircraft_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->aircraft_ht);
	hts->aircraft_ht=new_value;
}

void set_reservation_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->reservation_ht);
	hts->reservation_ht=new_value;
}
