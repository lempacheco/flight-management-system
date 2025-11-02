#include "../../include/queries/query1.h"


// id -> code
void query1(GHashTable* airport_ht, char code[], const char* filename_output){
	if (validate_code(code)==0) return;

	Airport* a = (Airport*)g_hash_table_lookup(airport_ht, code);
	if (!a) return;

	FILE* file = fopen(filename_output, "a");
	if (!file) return;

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

	fprintf(file, "%s;%s;%s;%s;%s\n", code, name, city, country, type);

	fclose(file);
}

