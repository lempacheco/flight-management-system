#ifndef QUERIES_UTILS_H
#define QUERIES_UTILS_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../loader/loader.h"
#include "../io/parser/parser.h"
#include "../io/output.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"
#include "query4.h"
#include "query5.h"
#include "query6.h"

/**
 * @brief Executes all commands listed in an input file.
 *
 *Reads a command file line by line, parses each command,
 *          determines the query number and output separator, executes
 *          the corresponding query, and writes the result to an output
 *          file. Additionally measures and prints execution time for
 *          each query type.
 *
 * @param db Pointer to the Database structure.
 * @param input_path Path to the file containing the commands.
 */
void execute_command(Database *db, const char *input_path);

/**
 * @brief Executes query 1 in batch mode.
 *
 *Validates the number of arguments, executes query 1 using
 *          airport, reservation, and flight managers, formats the result,
 *          and writes it to the specified output file.
 *
 * @param db Pointer to the Database structure.
 * @param tokens Array of strings with the command arguments.
 * @param result_path Path to the output file.
 * @param count Number of tokens in the command.
 * @param separator Output field separator.
 */
void execute_query1(Database *db,
                    char **tokens,
                    char *result_path,
                    int count,
                    char separator);

/**
 * @brief Executes query 2 in batch mode.
 *
 *Parses the minimum number of flights and optional manufacturer
 *          filter, executes query 2, formats the resulting aircraft list,
 *          and writes it to the output file.
 *
 * @param db Pointer to the Database structure.
 * @param tokens Array of strings with the command arguments.
 * @param result_path Path to the output file.
 * @param count Number of tokens in the command.
 * @param separator Output field separator.
 */
void execute_query2(Database *db,
                    char **tokens,
                    char *result_path,
                    int count,
                    char separator);

/**
 * @brief Executes query 3 in batch mode.
 *
 *Executes query 3 to determine the airport with the most
 *          departures between two dates, formats the result, and
 *          writes it to the output file.
 *
 * @param db Pointer to the Database structure.
 * @param tokens Array of strings with the command arguments.
 * @param result_path Path to the output file.
 * @param count Number of tokens in the command.
 * @param separator Output field separator.
 */
void execute_query3(Database *db,
                    char **tokens,
                    char *result_path,
                    int count,
                    char separator);

/**
 * @brief Executes query 4 in batch mode.
 *
 *Executes query 4 with or without date filters, determines
 *          the passenger that spent the most time in the weekly top 10,
 *          formats the result, and writes it to the output file.
 *
 * @param db Pointer to the Database structure.
 * @param tokens Array of strings with the command arguments.
 * @param result_path Path to the output file.
 * @param count Number of tokens in the command.
 * @param separator Output field separator.
 */
void execute_query4(Database *db,
                    char **tokens,
                    char *result_path,
                    int count,
                    char separator);

/**
 * @brief Executes query 5 in batch mode.
 *
 *Executes query 5 to obtain the airlines with the highest
 *          average delay per flight, formats the results, and writes
 *          them to the output file.
 *
 * @param db Pointer to the Database structure.
 * @param tokens Array of strings with the command arguments.
 * @param result_path Path to the output file.
 * @param count Number of tokens in the command.
 * @param separator Output field separator.
 */
void execute_query5(Database* db,
                    char** tokens,
                    char* result_path,
                    int count,
                    char separator);

/**
 * @brief Executes query 6 in batch mode.
 *
 *Builds the nationality string from the command arguments,
 *          executes query 6 to determine the airport with the most
 *          arrivals of passengers of a given nationality, formats
 *          the result, and writes it to the output file.
 *
 * @param db Pointer to the Database structure.
 * @param tokens Array of strings with the command arguments.
 * @param result_path Path to the output file.
 * @param count Number of tokens in the command.
 * @param separator Output field separator.
 */
void execute_query6(Database *db,
                    char **tokens,
                    char *result_path,
                    int count,
                    char separator);

void execute_command(Database*, const char*);
void execute_query1(Database*, char**, char*, int, char);
void execute_query2(Database*, char**, char*, int, char);
void execute_query3(Database*, char**, char*, int, char);
void execute_query4(Database*, char**, char*, int, char);
void execute_query5(Database*, char**, char*, int, char);
void execute_query6(Database*, char**, char*, int, char);



#endif
