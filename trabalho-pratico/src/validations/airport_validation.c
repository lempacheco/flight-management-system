#include "../../include/validations/airport_validation.h"

#include <string.h>
#include <stdlib.h>

#include "../../include/validations/datetime_validation.h"
#include "../../include/validations/utils_validation.h"

int validate_airport_code (char code[]){
	if (code[0] == '\0') {
		return 0;
	}

	int i, r=1;
	int len = strlen(code);

	if (len!=3) return 0;

	for (i=0; r==1 && code[i]!='\0'; i++){
		if(code[i]>90 || code[i]<65) {
			r=0;
		}
	}

	return r;
}

int validate_icao (char icao[]){
	int i, r=1;
	int len = strlen(icao);

	if (len!=4) return 0;

	for (i=0; r==1 && i<4; i++){
		if(icao[i]>90 || icao[i]<65) {
			r=0;
		}
	}

	return r;
}

int validate_latitude_longitude_syntactic (const char* value){
	int i, r=1;

	// if the value is negative
	if (value[0] == '-') {
		if (value[1]=='.') r=0;
		for(i=1; r==1 && value[i]!='\0'; i++){
			if (!((value[i]>='0' && value[i]<='9') || value[i] == '.')) r=0;
		}
	} else {
		if (value[0]=='.') r=0;
		for(i=0; r==1 && value[i]!='\0'; i++){
			if (!((value[i]>='0' && value[i]<='9') || value[i] == '.')) r=0;
		}
	}

	return r;
}

int validate_latitude(const char *value){
    if (!validate_latitude_longitude_syntactic(value)) return 0;

    float lat = atof(value);

    if (lat < -90 || lat > 90) return 0;
    else return 1;
}

int validate_longitude(const char *value){
    if (!validate_latitude_longitude_syntactic(value)) return 0;

    float lon = atof(value);

    if (lon < -180 || lon > 180) return 0;
    else return 1;
}

int validate_airport_type (const char* type){
	return (strcmp(type, "small_airport")==0 ||
		    strcmp(type, "medium_airport")==0 ||
		    strcmp(type, "large_airport")==0 ||
		    strcmp(type, "heliport")==0 ||
		    strcmp(type, "seaplane_base")==0
		    );
}

int validate_airport(char **attributes, int size_attributes) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_airport_code(attributes[0]) &&
            validate_latitude(attributes[4]) &&
            validate_longitude(attributes[5])  &&
            validate_icao(attributes[6]) &&
            validate_airport_type(attributes[7])
            );
}
