#include "../../include/validations/reservation_validation.h"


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
