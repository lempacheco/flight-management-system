#include "../../include/validations/validacoes.h"

/* Functions return 1 when de parameter is valid, and 0 when the parameter is invalid */

int validate_parameter_empty(char** attributes, int size_attributes) {
    if (!attributes) return 0; // empty list -> invalid

	int r=1;
    for (int i = 0; r==1 && i<size_attributes; i++) {
        const char* param = attributes[i];
        if (!param || param[0] == '\0') {
            r = 0; // param null -> invalid
        }
    }

    return r;
}

void write_to_error_file(FILE* errors_file, char** attributes, int size_attributes){
    fprintf(errors_file, "\"");
    int i;
    for (i=0; i<size_attributes-1; i++){
        fprintf(errors_file, "%s\",\"", attributes[i]);
    }
    fprintf(errors_file, "%s", attributes[i]);
    fprintf(errors_file, "\"\n");
    return;
}

/* VALIDATE AIRPORT PARAMETERS */

int validate_code (char code[]){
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
	if (icao[0] == '\0') {
		return 0;
	}

	int i, r=1;
	int len = strlen(icao);

	if (len!=4) return 0;

	for (i=0; r==1 && icao[i]!='\0'; i++){
		if(icao[i]>90 || icao[i]<65) {
			r=0;
		}
	}

	return r;
}

int validate_latitude_longitude (const char* value){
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

int validate_airport_type (const char* type){
	return (strcmp(type, "small_airport")==0 ||
		    strcmp(type, "medium_airport")==0 ||
		    strcmp(type, "large_airport")==0 ||
		    strcmp(type, "heliport")==0 ||
		    strcmp(type, "seaplane_base")==0
		    );
}

/* VALIDATE PASSENGER PARAMETERS */

int validate_email (const char* email){
	if(email == NULL || strchr(email, '@') == NULL) return 0;

	int r=1;
	// check username

	int i, j, k;
	for (i=0; r==1 && email[i]!='@' && email[i]!='\0'; i++){
	if (!((email[i]>= 'a' && email[i]<= 'z') || (email[i]>='0' && email[i]<='9') || email[i] == '.')) r=0;
	}

	// check <lstring>
    j = i + 1;
    if (email[j] == '.' || email[j] == '\0') return 0;
    for (; r==1 && email[j] != '.' && email[j] != '\0'; j++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 0;
    }

	// check <rstring>
	j++;
	k = 0;
    for (; r==1 && email[j] != '\0'; j++, k++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 0;
    }

    if (k < 2 || k > 3) r = 0;

	return r;
}

int validate_document_number(char* document_number){
	int i,r=1;

    if (document_number == NULL || strlen(document_number)!=9) return 0;

    for(i=0; r==1 && i<9; i++){
        if (!(isdigit(document_number[i]))) r = 0;
    }
	return r;
}

int validate_gender (const char* gender){
	return (strcmp(gender, "F")==0 ||
			strcmp(gender, "M")==0 ||
			strcmp(gender, "O")==0
		  );
}

/* VALIDATE RESERVATION PARAMETERS */

int validate_reservation_id(char* reservation_id){
	int i,r=1;
    if (reservation_id != NULL && reservation_id[0]=='R' && strlen(reservation_id)!=10) return 0;
    for(i=1;r==1&&i<10;i++){
        if (!(isdigit(reservation_id[i]))) r = 0;
    }
	return r;
}

int validate_flight_ids(char** flight_ids){
	int i,j,r=1;

	if (flight_ids != NULL) return 0;
	for(i=0; r==1 && i<2; i++){
		if (flight_ids[i] != NULL && strlen(flight_ids[i])!=7) return 0;
		for(j=0; r==1 && j<2; j++)
			if(!(isalpha(flight_ids[i][j]))) r= 0;
		for(j=2; r==1 && j<7; j++){
			if(!(isdigit(flight_ids[i][j]))) r= 0;
		}
	}

	return r;
}

int validate_seat(char* seat){
	int i,r=1;

	for(i=0;r==1 && i<2;i++){
		if(!isdigit(seat[i]))r=0;
	}
	if(!isalpha(seat[i]))r=0;

	return r;
}

int validate_extra_luggage(int extra_luggage){
	if(extra_luggage!=0||extra_luggage!=1)return 0;
	return 1;
}


int validate_priority_boarding(int priority_boarding){
	if(priority_boarding!=0||priority_boarding!=1)return 0;
	return 1;
}
