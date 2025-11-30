#include "../../include/validations/reservation_validation.h"


int validate_reservation_id(char* reservation_id){
	int i,r=1;
    if (reservation_id == NULL) return 0;
	if (strlen(reservation_id)!=10) return 0;
	if (reservation_id[0] != 'R') return 0;

    for(i=1; r==1 && i<10; i++){
        if (!(reservation_id[i] >= '0' && reservation_id[i] <= '9')) r = 0;
    }
	return r;
}

int validate_reservation_flight_ids(char* flight_ids){
	int i, r=1;

	if (flight_ids == NULL) return 0;

	int len = strlen(flight_ids);
	if(len != 22 && len != 11) return 0;

	//validate symbols
	for (i=0; r && i<len; i++){
	    if (i==2 || i==13){
			i+=7;
		}else if (i==0){
			if (flight_ids[i] != '[') r=0;
		}else if(i==1 || i==9 || i==12 || i==20){
		    if (flight_ids[i] != '\'') r=0;
		}else if(i==10){
		    if (len==11){
				if (flight_ids[i] != ']') r=0;
			}else{
			    if (flight_ids[i] != ',') r=0;
			}
		}else if(i==11){
		    if (flight_ids[i] != ' ') r=0;
		}else if(i==21){
		    if (flight_ids[i] != ']') r=0;
		}
	}
	if (!r) return 0;

	// validate ids
	char flight_id1[8], flight_id2[8];
	strncpy(flight_id1, flight_ids+2, 7);
	flight_id1[7] = '\0';
	if (len == 22){
        strncpy(flight_id2, flight_ids+13, 7);
        flight_id2[7] = '\0';
	}
	if (len == 11){
		return (validate_flight_id(flight_id1));
	}
	else return (validate_flight_id(flight_id1) && validate_flight_id(flight_id2));
}

int validate_reservation_seat(char* seat){
	int len;
	len = strlen(seat);

	if (len != 2 && len != 3) return 0;

	if (!(seat[0]>='0' && seat[0]<='9')) return 0;

	if(len == 3){
		if (!(seat[1]>='0' && seat[1]<='9')) return 0;
	}

	if (!(seat[len-1]>='A' && seat[len-1]<='Z')) return 0;

	return 1;
}

int validate_reservation_extra_luggage(char* extra_luggage){
	return (strcmp(extra_luggage, "true")==0 || strcmp(extra_luggage, "false")==0);
}

int validate_reservation_priority_boarding(char* priority_boarding){
	return (strcmp(priority_boarding, "true")==0 || strcmp(priority_boarding, "false")==0);
}

/* int validate_reservation_valid_flights(char* attributes, GHashTable* flight_ht){
    int valid = 1;
	char** flight_ids = string_to_reservation_flight_ids(attributes);

	if(flight_ids[0] == NULL) {
		if (flight_ids[1]!=NULL) free(flight_ids[1]);
		free(flight_ids);
		return 0;
	}

    Flight* f1 = g_hash_table_lookup(flight_ht, flight_ids[0]);

    if(f1==NULL) {
		free(flight_ids[0]);
		if (flight_ids[1]!=NULL) free(flight_ids[1]);
		free(flight_ids);
		return 0;
	}

    Flight* f2;

    if (flight_ids[1]!=NULL) {
		f2 = g_hash_table_lookup(flight_ht, flight_ids[1]);
        if(f2==NULL) valid=0;
        else {
			if (strcmp(get_flight_destination(f1), get_flight_origin(f2))==0) valid=1;
			else valid = 0;
		}
    }

	free(flight_ids[0]);
	if (flight_ids[1]!=NULL) free(flight_ids[1]);
	free(flight_ids);
    return valid;

} */


char** string_to_reservation_flight_ids(char* s){
    int n_ids;

    if(s[10]==',') n_ids = 2;
    else n_ids = 1;

    char** r = malloc(2 * sizeof(char*));
    if (!r) return NULL;

    r[0] = malloc(8*sizeof(char));
    strncpy(r[0], s+2, 7);
    r[0][7] = '\0';

    if(n_ids == 2){
        r[1] = malloc(8*sizeof(char));
        if (!r[1]) { free(r[0]); free(r); return NULL; }
        strncpy(r[1], s+13, 7);
        r[1][7] = '\0';
    }
    else r[1] = NULL;

    return r;
}

int validate_reservation_valid_flights(char* attributes, FlightManager* flight_manager){
    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);

	if (!attributes || !flight_ht) return 0;

    char **ids = string_to_reservation_flight_ids(attributes);
    if (!ids || !ids[0]) {
        if (ids) free(ids);
        return 0;
    }

    Flight *f1 = g_hash_table_lookup(flight_ht, ids[0]);
    if (!f1) {
        free(ids[0]);
        if (ids[1]) free(ids[1]);
        free(ids);
        return 0;
    }

    if (!ids[1]) {
        free(ids[0]);
        free(ids);
        return 1;
    }

    // (dest(f1) == orig(f2))
    Flight *f2 = g_hash_table_lookup(flight_ht, ids[1]);
    int ok = 1;
    if (!f2) {
        ok = 0;
    } else {
        const char *dest1 = get_flight_destination(f1);
        const char *orig2  = get_flight_origin(f2);
        if (!dest1 || !orig2 || strcmp(dest1, orig2) != 0) ok = 0;
    }

    free(ids[1]);
    free(ids[0]);
    free(ids);
    return ok;
}


int validate_reservation_valid_passengers(char* document_number, PassengerManager* passanger_manager){
	GHashTable* passenger_ht = get_all_passengers_by_id(passanger_manager);
    Passenger* p = g_hash_table_lookup(passenger_ht, document_number);
    return (p != NULL);
}

/*
    char reservation_id[11]; // 'R' followed by 9 digits
    char* flight_ids[8]; //max of 2 flight ids
    char document_number[10]; // 9 digits
    char seat[4]; // 2 digits folowed by 1 char
    float price;
    int extra_luggage; // 1 or 0
    int priority_boarding; //1 ou 0;
    const char* qr_code;
*/

int validate_reservation(char **attributes, int size_attributes, PassengerManager* passenger_manager, FlightManager* flight_manager) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;


    return (validate_reservation_id(attributes[0]) &&
            validate_reservation_flight_ids(attributes[1]) &&
            validate_passenger_document_number(attributes[2]) &&
            validate_reservation_seat(attributes[3]) &&
            validate_reservation_extra_luggage(attributes[5]) &&
            validate_reservation_priority_boarding(attributes[6])&&
            validate_reservation_valid_flights(attributes[1], flight_manager)&&
            validate_reservation_valid_passengers( attributes[2], passenger_manager)
          );
}
