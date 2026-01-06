#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <glib.h>
#include <stdio.h>
#include "time.h"
#include "../../../include/database/database.h"
#include "../../../include/io/file.h"
#include "../../../include/validations/passenger_validation.h"
#include "../../../include/validations/reservation_validation.h"
#include "../../../include/queries/query1.h"

#define SEPARATOR "\",\""

typedef enum modelType{
    AIRCRAFT, AIRPORT, FLIGHT, PASSENGER, RESERVATION
}ModelType;

/**
 * @brief Returns today's date as an array of three integers.
 *
 * The array contains year, month, and day in that order.
 * Memory is dynamically allocated and must be freed by the caller.
 *
 * @return Pointer to an integer array of size 3: {year, month, day}.
 */
int* get_today(void);

/**
 * @brief Trims leading and trailing quotes, newlines, and whitespace from a string.
 *
 * Removes '\n', '\r', spaces, tabs, and optional enclosing double quotes.
 *
 * @param line Input string to trim.
 * @return Pointer to the trimmed string (may point inside the original string).
 */
char* trim_quotes_and_newlines(char* line);

/**
 * @brief Separates a string at the first occurrence of a separator.
 *
 * Replaces the separator with a null terminator and updates the pointer
 * to the remaining string.
 *
 * @param line Pointer to the string to split. Will be updated to point after the separator.
 * @param separator Separator string to split at.
 * @return Pointer to the token before the separator.
 */
char* string_separator(char** line, const char* separator);

/**
 * @brief Parses a line into tokens based on a predefined separator.
 *
 * Each token is placed into the provided tokens array. The original
 * line string is modified in-place.
 *
 * @param line Line to parse.
 * @param tokens Array to store pointers to tokens.
 * @param num_tokens Maximum number of tokens to parse.
 * @return Number of tokens successfully parsed.
 */
int parse_line(char* line, char* tokens[], int num_tokens);

/**
 * @brief Parses a dataset file and populates the database with valid entries.
 *
 * This function reads the dataset line by line, validates each record
 * based on its model type, adds valid entries to the database, and writes
 * invalid records to the errors file.
 *
 * @param datasets_directory Directory containing dataset files.
 * @param results_directory Directory to store results and errors.
 * @param dataset_filename Name of the dataset file.
 * @param errors_filename Name of the errors file.
 * @param max_line_size Maximum line size for reading the file.
 * @param n_tokens Number of tokens expected per line.
 * @param model_type Type of model to parse (Aircraft, Airport, Flight, Passenger, Reservation).
 * @param db Pointer to the Database to populate.
 */
void parse_model(const char* datasets_directory,
                 const char* results_directory,
                 const char* dataset_filename,
                 const char* errors_filename,
                 int max_line_size,
                 int n_tokens,
                 ModelType model_type,
                 Database* db);

/**
 * @brief Parses a command line into tokens separated by spaces.
 *
 * This function splits a command line into individual words, using spaces
 * as delimiters.  The original string is
 * modified in-place by replacing the spaces with null terminators.
 * 
 * @param line Input command line string.
 * @param tokens Array to store token pointers.
 * @param num_tokens Maximum number of tokens.
 * @return Number of tokens parsed.
 */
int parse_command(char* line, char* tokens[], int num_tokens);

/**
 * @brief Returns the ISO week (starting Sunday) for a given datetime string.
 *
 *  Auxiliar function that constructs a string representing the Sunday of the week for a given
 * datetime in "YYYY-MM-DD" format.
 *
 * @param departure Datetime string in "YYYY-MM-DD" or "YYYY-MM-DD HH:MM" format.
 * @return Pointer to a string representing the week's Sunday ("YYYY-MM-DD").
 *         Memory must be freed by the caller.
 */
char* get_week_by_datetime(char departure[]);

/**
 * @brief Updates the weekly total revenue for a passenger.
 *
 * Auxiliar function tah if the week table does not exist, it is created. Then the total for
 * the passenger (identified by `doc`) is updated or initialized.
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @param doc Passenger document number.
 * @param price Price of the reservation to add.
 * @param week_key String representing the week (e.g., "2026-01-04").
 */
void update_week(ReservationManager* reservation_manager, const char* doc, float price, char* week_key);

#endif