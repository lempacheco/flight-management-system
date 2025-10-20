#include "../include/aeronaves.h"

typedef struct aircrafts {
	char* identifier;
	char* manufacturer;
	char* model;
	int year[4]; //struct data
	int capacity;
	int range;
} Aircrafts;
