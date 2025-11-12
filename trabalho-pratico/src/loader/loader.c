#include "../../include/loader/loader.h"
#include "glib.h"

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

int load_model(const char* filename, const char* errors_filename, HashTables* ht, Model model){
    int len;
    FILE* file = fopen(filename, "r");

	if (file == NULL) {
        printf("Error opening file: '%s'.\n", filename);
        return 0;
    }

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

		if (model == PASSENGER) construct_passenger(tokens, get_passenger_ht(ht), errors_file, max_tokens);
		if (model == AIRCRAFT) construct_aircraft(tokens, get_aircraft_ht(ht), errors_file, max_tokens);
 		if (model == RESERVATION) construct_reservation(tokens, get_reservation_ht(ht), get_passenger_ht(ht), get_flight_ht(ht), errors_file, max_tokens);
		if (model == FLIGHT) construct_flight(tokens, get_flight_ht(ht), errors_file, max_tokens);
		if (model == AIRPORT) construct_airport(tokens, get_airport_ht(ht), errors_file, max_tokens);
	}

	fclose(errors_file);
	fclose(file);
	return 1;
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
	char* aircraft_errors_filename = create_filename(RESULTS_FOLDER_PATH, "aircrafts_errors.csv");
	char* airport_errors_filename = create_filename(RESULTS_FOLDER_PATH, "airports_errors.csv");
	char* passenger_errors_filename = create_filename(RESULTS_FOLDER_PATH, "passengers_errors.csv");
	char* flight_errors_filename = create_filename(RESULTS_FOLDER_PATH, "flights_errors.csv");
	char* reservation_errors_filename = create_filename(RESULTS_FOLDER_PATH, "reservations_errors.csv");

	// firts lines

	//parse files and load hashtables
	int r;

	printf("Completed\n\tParsing models...\n");
	printf("\t\tAircraft...");
	r = load_model(aircraft_filename, aircraft_errors_filename, hts, AIRCRAFT);
	if(r == 1){
		printf("Completed\n\t\tAirport...");
		r = load_model(airport_filename, airport_errors_filename, hts, AIRPORT);
	}
	if(r == 1){
		printf("Completed\n\t\tPassenger...");
		r = load_model(passenger_filename, passenger_errors_filename, hts, PASSENGER);
	}
	if(r == 1){
		printf("Completed\n\t\tFlight...");
		r = load_model(flight_filename, flight_errors_filename, hts, FLIGHT);
	}
	if(r == 1){
		printf("Completed\n\t\tReservation...");
		r = load_model(reservation_filename, reservation_errors_filename, hts, RESERVATION);
	}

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

