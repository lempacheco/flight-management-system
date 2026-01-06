#ifndef BATCH_H
#define BATCH_H

#include <glib.h>
#include "../loader/loader.h"
#include "../database/database.h"
#include "../queries/queries_utils.h"
#include "../queries/query1.h"
#include "../queries/query3.h"

/**
 * @brief Allocates and initializes a Reservation structure.
 *
 * Executes all query instructions in the given txt file on the dataset. 
 * Both are given whilw calling the program.
 * 
 * @param argc array of strings containing arguments given in program call.
 */
void batch(char** argc);

#endif
