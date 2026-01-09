#include "../../include/modes/batch.h"

#include <glib.h>
#include <stdio.h>

#include "../../include/loader/loader.h"
#include "../../include/database/database.h"
#include "../../include/queries/query_runner.h"

void batch(char** argc){
    printf("%s, %s, %s\n", argc[0], argc[1], argc[2]);

    //initialize hashtables
	Database* db = create_database();

	//load hashtables
    int r = loader(db, argc[1]);

    if (r) execute_command(db, argc[2]);

	// destroy hashtables
	destroy_database(db);
}
