#include "include/parser.h"

void programaPrincipal(char* path){
	GHashTable* airportHT = airportHTNew();

	feeder(path, airportHT);

	g_hash_table_destroy(airportHT);
}

int main(){

	programaPrincipal("datasets/");

	return 0;
}