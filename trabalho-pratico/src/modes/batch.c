#include "../../include/modes/batch.h"

void batch(){
    //initialize hashtables
    GHashTable* airport_ht = airport_ht_new();

    //load hashtables
	loader(airport_ht);

	//destroy hashtables
	g_hash_table_destroy(airport_ht);
}
