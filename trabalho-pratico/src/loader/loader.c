#include "../../include/loader/loader.h"

char* create_filename(const char* data_folder, const char* name){

	if (!data_folder) return NULL;
	int l1 = strlen(data_folder);
	//int l2 = strlen(name);

	static char filename [PATH_MAX];

	strcpy(filename, data_folder);
	strcpy(filename+l1, name);

	//filename[l1+l2] = '\0';

	return filename;
}

void load_model(const char* filename, const char* errors_filename, Database* db, Model model){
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
	while ((result = fgets(line, MAX_LINE_SIZE, file)) != NULL) {
	    len = strlen(result);
		if (len > 0 && (result[len - 1] == '\n' || result[len - 1] == '\r')) result[--len] = '\0';
		parse_line(line, tokens, max_tokens);

		if (model == PASSENGER) construct_passenger(tokens, get_passenger_manager(db), errors_file, max_tokens);
		if (model == AIRCRAFT) construct_aircraft(tokens, get_aircraft_manager(db), errors_file, max_tokens);
 		if (model == RESERVATION) construct_reservation(tokens, get_reservation_manager(db), get_passenger_manager(db), get_flight_manager(db), errors_file, max_tokens);
		if (model == FLIGHT) construct_flight(tokens, get_flight_manager(db), errors_file, max_tokens, get_aircraft_manager(db));
		if (model == AIRPORT) construct_airport(tokens, get_airport_manager(db), errors_file, max_tokens);
	}

	fclose(errors_file);
	fclose(file);
}

void loader(Database* db, const char* path){
    //create filenames
	char airport_filename [PATH_MAX];
	strcpy(airport_filename, create_filename(path, "/airports.csv"));
	char passenger_filename [PATH_MAX];
	strcpy(passenger_filename, create_filename(path, "/passengers.csv"));
	char flight_filename [PATH_MAX];
	strcpy(flight_filename, create_filename(path, "/flights.csv"));
	char aircraft_filename [PATH_MAX];
	strcpy(aircraft_filename, create_filename(path, "/aircrafts.csv"));
	char reservation_filename [PATH_MAX];
	strcpy(reservation_filename, create_filename(path, "/reservations.csv"));

	//create errors filenames
	printf("\tCreating errors filenames...");
	char aircraft_errors_filename[PATH_MAX];
	strcpy(aircraft_errors_filename,create_filename(RESULTS_FOLDER_PATH, "aircrafts_errors.csv"));
	char airport_errors_filename [PATH_MAX];
	strcpy(airport_errors_filename, create_filename(RESULTS_FOLDER_PATH, "airports_errors.csv"));
	char passenger_errors_filename [PATH_MAX]; 
	strcpy(passenger_errors_filename, create_filename(RESULTS_FOLDER_PATH, "passengers_errors.csv"));
	char flight_errors_filename [PATH_MAX];
	strcpy(flight_errors_filename, create_filename(RESULTS_FOLDER_PATH, "flights_errors.csv"));
	char reservation_errors_filename [PATH_MAX];
	strcpy(reservation_errors_filename, create_filename(RESULTS_FOLDER_PATH, "reservations_errors.csv"));

	// firts lines

	//parse files and load hashtables
	printf("Completed\n\tParsing models...\n");
	printf("\t\tAircraft...");
	load_model(aircraft_filename, aircraft_errors_filename, db, AIRCRAFT);
	printf("Completed\n\t\tAirport...");
	load_model(airport_filename, airport_errors_filename, db, AIRPORT);
	printf("Completed\n\t\tPassenger...");
	load_model(passenger_filename, passenger_errors_filename, db, PASSENGER);
	printf("Completed\n\t\tFlight...");
	load_model(flight_filename, flight_errors_filename, db, FLIGHT);
	printf("Completed\n\t\tReservation...");
 	load_model(reservation_filename, reservation_errors_filename, db, RESERVATION);

	printf("Completed\n");
}