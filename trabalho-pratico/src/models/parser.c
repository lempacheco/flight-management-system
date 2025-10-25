#include "../../include/parser.h"

// separates string

char *myStrsep(char **stringp, char delim){
	if (*stringp == NULL) return NULL;

	char* start = *stringp;
	char* end = strchr(start, delim);

	if (end!=NULL){
		*end = '\0';
		*stringp = end + 1;
	}
	else{
		*stringp = NULL;
	}

	return start;
}

// separates lines and generates tokens

int parseLine (char *line, char* tokens[], int nTokens, char delim){
	int count = 0;

	char* token = myStrsep(&line, delim);

	while(token != NULL && count < nTokens) {
		tokens[count] = token;
		count++;

		token = myStrsep(&line, delim);
	}

	return count;
}

int parseFile(FILE* file, char delim, GHashTable* airportHT){
	char line[16384];
	char* tokens[9];

	char* result;

	// Skip headers of the file
	fgets(line, 16384, file);

	while ((result = fgets(line, 16384, file)) != NULL) {
		if (result[strlen(result) - 1] == '\n') {
		result[strlen(result) - 1] = '\0';
		}
		parseLine(line, tokens, 8, delim);

		constructAirport(tokens, airportHT);
	}

	return 0;
}

void addAirport(GHashTable* airportHT, Airport* airport){
	char* id = strdup(getAirportCode(airport));
	g_hash_table_insert(airportHT, id, airport);
}

AirportTypes string2AirportType (char* str){

	if (strcmp(str, "small_airport")==0) return small_airport;
	if (strcmp(str, "medium_airport")==0) return medium_airport;
	if (strcmp(str, "large_airport")==0) return large_airport;
	if (strcmp(str, "heliport")==0) return heliport;
	if (strcmp(str, "seaplane_base")==0) return seaplane_base;
}

void constructAirport(char **attributes, GHashTable* airportHT) {
  	//se der erro
	//falta converter antes de passar no createAirport!!!!!!

	Airport* airport = createAirport(attributes[0], attributes[1], attributes[2], attributes[3], atof(attributes[4]), atof(attributes[5]), attributes[6], string2AirportType(attributes[7]));

  	addAirport(airportHT, airport);
}

GHashTable* airportHTNew(){
  	GHashTable* airportHT = g_hash_table_new_full(
      	g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)destroyAirport);

	return airportHT;
}

void feeder(char* path, GHashTable* airportHT){
	char airportFilename[23] = "datasets/airports.csv\0";

	FILE* fileAirport = fopen(airportFilename, "r");

	const char* delim = strdup(";");

	parseFile(fileAirport, delim, airportHT);

	fclose(fileAirport);
}