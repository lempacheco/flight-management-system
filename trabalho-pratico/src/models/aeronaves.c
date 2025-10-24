#include "../include/aeronaves.h"

typedef struct aircraft {
	char* identifier;
	char* manufacturer;
	char* model;
	Datetime* year;
	int capacity;
	int range;
} Aircraft;

char* getIdentifier(Aircraft aircraft){
    return aircraft.identifier;
};

char* getManufacturer(Aircraft aircraft){
    return aircraft.manufacturer;
};

char* getModel(Aircraft aircraft){
    return aircraft.model;
};

int getYearAircraft(Aircraft aircraft){
    return getYear(aircraft.year);
};

int getCapacity(Aircraft aircraft){
    return aircraft.capacity;
};

int getRange(Aircraft aircraft){
    return aircraft.range;
};