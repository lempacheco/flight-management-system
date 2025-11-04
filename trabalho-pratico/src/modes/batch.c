#include "../../include/modes/batch.h"

// make
//./programa-principal dataset-errors/ input.txt

void batch(char** argc){
    printf("%s, %s, %s\n", argc[0], argc[1], argc[2]);
    printf("Mode: batch\n");
    //initialize hashtables
	HashTables* hts = create_hash_tables();

	//load hashtables
	printf("Loading hashtables...\n");
	loader(hts, argc[1]);

	execute_command(hts, argc[2]);

	//destroy hashtables
	destroy_hash_tables(hts);
}
