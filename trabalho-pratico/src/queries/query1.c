#include "../../include/queries/query1.h"


// id -> icao
void query1(GHashTable* airport_ht, const char* icao){
	Airport* a = (Airport*)g_hash_table_lookup(airport_ht, icao);

	if (a==NULL) return;

	char* code = get_airport_code(a);
	const char* name = get_airport_name(a);
	const char* city = get_airport_city(a);
	const char* country = get_airport_country(a);
	char* type;
	if (get_airport_type(a) == 0) {
		type = "small_airport";
	} else if (get_airport_type(a) == 1) {
		type = "medium_airport";
	} else if (get_airport_type(a) == 2) {
		type = "large_airport";
	} else if (get_airport_type(a) == 3) {
		type = "heliport";
	} else {
		type = "seaplane_base";
	}

	printf("%s;%s;%s;%s;%s", code, name, city, country, type);

}


