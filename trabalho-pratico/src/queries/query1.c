#include "../../include/queries/query1.h"

typedef struct query1_result{
    char code[4];
    const char *name;
    const char *city;
    const char *country;
    const char *type;
    int valid;
} Query1Result;

Query1Result query1(AirportManager* airport_manager, const char code[]){
	Query1Result result;

	strncpy(result.code, code, sizeof(result.code) - 1);
    result.code[sizeof(result.code) - 1] = '\0';

	result.valid = 1;

	if (validate_airport_code(code)==0) {
		result.valid = 0;
		return result;
	}

	Airport* a = get_airport_by_id(airport_manager, code);
	if (!a) {
		result.valid = 0;
		return result;
	}

    result.name    = get_airport_name(a);
    result.city    = get_airport_city(a);
    result.country = get_airport_country(a);

	if (get_airport_type(a) == 0) {
		result.type = "small_airport";
	} else if (get_airport_type(a) == 1) {
		result.type = "medium_airport";
	} else if (get_airport_type(a) == 2) {
		result.type = "large_airport";
	} else if (get_airport_type(a) == 3) {
		result.type = "heliport";
	} else {
		result.type = "seaplane_base";
	}

	return result;
}

/* const char* get_q1_code(const Query1Result *r){
	return r->code;
}

const char* get_q1_city(const Query1Result *r){
	return r->city;
}

const char* get_q1_name(const Query1Result *r){
	return r->name;
}

const char* get_q1_country(const Query1Result *r){
	return r->country;
}

const char* get_q1_type(const Query1Result *r){
	return r->type;
}

int get_q1_valid (const Query1Result *r){
	return r->valid;
} */