#ifndef LOADER_H
#define LOADER_H

#include "../database/database.h"

/**
 * @brief Structure containing metadata about a dataset model.
 *
 * This structure stores all the information required to load and parse
 *          a specific dataset, including the dataset filename, the filename for
 *          invalid entries, the expected number of tokens per line,
 *          and the corresponding model type.
 */
typedef struct modelInfo ModelInfo;

/**
 * @brief Loads all datasets into the database.
 *
 * Iterates over all defined models in the model_info array and calls
 *          parse_model for each dataset. This function is responsible for
 *          triggering the parsing, validation, and insertion of all records
 *          into the appropriate managers within the database.
 *
 * @param db Pointer to the Database structure where all parsed data will be stored.
 * @param path Path to the directory containing the dataset CSV files.
 * @return 1 
 */
int loader(Database*, const char*);
#endif
