#include "../../include/parser.h"

// separates string
#define SEPARATOR "\",\""

char* string_separator(char** line, const char* separator) {
  if (*line == NULL) {
    return NULL;
  }

  char* start = *line;
  char* end = strstr(start, separator);

  if (end != '\0') {
    *end = '\0';
    *line = end + strlen(separator);
  } else {
    *line = NULL;
  }

  return start;
}

int parseLine(char* line, char* tokens[], int num_tokens) {
    int token_count = 0;

  // remove as aspas da ponta
    int len = strlen(line);
    if(len>0 && line[0]=='\"' && line[len-1] == '\"'){
        line[len-1] = '\0';
        line+=1;
    }

    char* token = string_separator(&line, SEPARATOR);

    while (token != NULL && token_count < num_tokens) {
        tokens[token_count] = token;
        token_count++;

        token = string_separator(&line, SEPARATOR);
    }

    return token_count;
}

int parseFile(FILE* file, GHashTable* airportHT){
	char line[16384];
	char* tokens[8];

	char* result;

	// Skip headers of the file
	fgets(line, 16384, file);

	while ((result = fgets(line, 16384, file)) != NULL) {
		if (result[strlen(result) - 1] == '\n') {
		result[strlen(result) - 1] = '\0';
		}
		parseLine(line, tokens, 8);

        constructAirport(tokens, airportHT);
	}


	return 0;
}

void addAirport(GHashTable* airportHT, Airport* airport){
	char* id = g_strdup(getAirportCode(airport));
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
    if (!attributes || !airportHT) {
        printf("ERRO1");
        return;
    }
	Airport* airport = createAirport(attributes[0],
                                     attributes[1],
                                     attributes[2],
                                     attributes[3],
                                     atof(attributes[4]),
                                     atof(attributes[5]),
                                     attributes[6],
                                     string2AirportType(attributes[7])
                                    );
    if (!airport){
        printf("ERRO");
        return;
    }
  	addAirport(airportHT, airport);
}

GHashTable* airportHTNew(){
    GHashTable* airportHT = g_hash_table_new_full(
        g_str_hash,          // usa hash de string
        g_str_equal,         // compara conteúdos da string
        g_free,              // liberta a chave (id duplicado)
        (GDestroyNotify)destroyAirport // liberta o valor
    );
    return airportHT;
}


void feeder(char* path, GHashTable* airportHT){
	char airportFilename[23] = "datasets/airports.csv\0";

	FILE* fileAirport = fopen(airportFilename, "r");

    parseFile(fileAirport, airportHT);

	fclose(fileAirport);
}

