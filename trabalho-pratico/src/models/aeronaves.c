#include "../../include/aeronaves.h"

typedef struct aircraft {
	char* identifier;
	char* manufacturer;
	char* model;
	Datetime* year;
	int capacity;
	int range;
} Aircraft;

