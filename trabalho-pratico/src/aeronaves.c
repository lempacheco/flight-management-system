#include "../include/aeronaves.h"
#include "../include/date.h"

typedef struct aircrafts {
	char* identifier;
	char* manufacturer;
	char* model;
	Datetime year;
	int capacity;
	int range;
} Aircrafts;
