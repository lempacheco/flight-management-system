/* #include "../../include/aeronaves.h"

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
}

char* getManufacturer(Aircraft aircraft){
    return aircraft.manufacturer;
}

char* getModel(Aircraft aircraft){
    return aircraft.model;
}

int getYearAircraft(Aircraft aircraft){
    return getYear(aircraft.year);
}

int getCapacity(Aircraft aircraft){
    return aircraft.capacity;
}

int getRange(Aircraft aircraft){
    return aircraft.range;
}

/* SETTERS */

/* void setIdentifier(Aircraft* aircraft, char* identifier){
    strcpy(aircraft->identifier,identifier);
}

void setManufacterer(Aircraft* aircraft, char* manufacterer){
    int i;
    for(i=0;i<2;i++){
        if(flightIds[i]!=NULL){
            free(reservation->flightIds[i]);
            reservation->flightIds[i]=strdup(flightIds[i]);
        }
    }
}

void setModel(Aircraft* aircraft, char* year){
    strcpy(reservation->documentNumber,documentNumber);
}

void setCapacity(Aircraft* aircraft, char* capacity){
    strcpy(reservation->seat,);
}

void setRange(Aircraft* aircraft, int Range){
    reservation->price=price;
}

void setExtraLuggage(Aircraft* aircraft, int extraLuggage){
    reservation->extraLuggage=extraLuggage;
}

void setQrCode(Reservation* reservation, char* qrCode){
    free(reservation->qrCode);
	reservation->qrCode = strdup(qrCode);
}

/* DESTROY */

/* void destroyResevation(Reservation* reservation){
    int i;

    for(i=0;i<2;i++){
        if(reservation->flightIds[i]!=NULL){
            free(reservation->flightIds[i]);
        }
    }
    free(reservation->qrCode);
    free(reservation);

}  */ 