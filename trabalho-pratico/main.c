#include "include/parser.h"

void programaPrincipal(char* path){
	GHashTable* airportHT = airportHTNew();

	feeder(path, airportHT);
}

int main(){

	programaPrincipal("datasets/");

	return 0;
}