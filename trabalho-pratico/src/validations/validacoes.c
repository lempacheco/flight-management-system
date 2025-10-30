#include "../../include/validations/validacoes.h"


int validate_code (char code[]){
	if (code == NULL) {
		return 1;
	}

	int i, r=0;
	int len = strlen(code);

	if (!(len<=3)) return 1;

	for (i=0; r!=1 && i<=len; i++){
		if(code[i]>90 || code[i]<65) {
			r=1;
		}
	}

	return r;
}

int validate_icao (char icao[]){
	if (icao[0] == '\0') {
		return 1;
	}

	int i, r=0;
	int len = strlen(icao);

	if (!(len<=4)) return 1;

	for (i=0; r!=1 && icao[i]!='\0'; i++){
		if(icao[i]>90 || icao[i]<65) {
			r=1;
		}
	}

	return r;
}

int validate_email (char* email){
	if(email == NULL || strchr(email, '@') == NULL) return 1;

	int r=0;
	// check username

	int i, j, k;
	for (i=0; r!=1 && email[i]!='@' && email[i]!='\0'; i++){
	if (!((email[i]>= 'a' && email[i]<= 'z') || (email[i]>='0' && email[i]<='9') || email[i] == '.')) r=1;
	}

	// check <lstring>
    j = i + 1;
    if (email[j] == '.' || email[j] == '\0') return 1;
    for (; email[j] != '.' && email[j] != '\0'; j++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 1;
    }

	// check <rstring>
	j++;
	k = 0;
    for (; email[j] != '\0'; j++, k++) {
        if (!(email[j] >= 'a' && email[j] <= 'z')) r = 1;
    }

    if (k < 2 || k > 3) r = 1;

	return r;
}


int validate_latitude_longitude (const char* value){
	int i, r=0;

	if (value[0] == '-') {
		if (value[1]=='.') r=1;
		for(i=1; r!=1 && value[i]!='\0'; i++){
			if (!((value[i]>='0' && value[i]<='9') || value[i] == '.')) r=1;
		}
	} else {
		if (value[0]=='.') r=1;
		for(i=0; r!=1 && value[i]!='\0'; i++){
			if (!((value[i]>='0' && value[i]<='9') || value[i] == '.')) r=1;
		}
	}

	return r;
}


/* int validate_reservation(Reservation* reservation){
	return(!(validate_reservation_id(reservation->reservation_id) && validate_flight_ids(reservation->flight_ids) && validate_document_number(reservation->document_number) && validate_seat(reservation->seat) && validate_extra_luggage(reservation->extra_luggage)));
}
 */

int validate_reservation_id(char* reservation_id){
	int i,r=0;
    if (reservation_id != NULL && reservation_id[0]=='R' && strlen(reservation_id)!=10) return 1;
    for(i=1;r==0&&i<10;i++){
        if (!(isdigit(reservation_id[i]))) r = 1;
    }
	return r;
}

int validate_flight_ids(char** flight_ids){
	int i,j,r=0;
	if (flight_ids != NULL) return 1;
	for(i=0;r=0&&i<2;i++){
		if (flight_ids[i] != NULL && strlen(flight_ids)!=7) return 1;
		for(j=0;r==0&&j<2;j++)
			if(!(isalpha(flight_ids[i][j]))) r= 1;
		for(j=2;r==0&&j<7;j++){
			if(!(isdigit(flight_ids[i][j]))) r= 1;
		}
	}
	return r;
}

int validate_document_number(char* document_number){
	int i,r=0;
    if (document_number != NULL && strlen(document_number)!=9) return 1;
    for(i=1;r==0 && i<9;i++){
        if (!(isdigit(document_number[i]))) r = 1;
    }
	return r;
}

int validate_seat(char* seat){
	int i,r=0;
	for(i=0;r==0 && i<2;i++){
		if(!isdigit(seat[i]))r=1;
	}
	if(!isalpha(seat[i]))r=1;
	return r;
}

int validate_extra_luggage(char* extra_luggage){
	if(extra_luggage!=0||extra_luggage!=1)return 1;
	return 0;
}


