#include "../../include/modes/batch.h"

void batch(){
    //initialize hashtables
	HashTables* hts = create_hash_tables();

    //load hashtables
	loader(hts);

	//destroy hashtables
	destroy_hash_tables(hts);
}
