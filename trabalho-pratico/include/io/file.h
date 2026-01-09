#ifndef FILE_H
#define FILE_H

#include <stdio.h>

/**
 * @brief Opens a file at the given path with the specified mode.
 *
 * Attempts to open a file using `fopen`. If the file cannot be opened,
 * prints an error message and exits the program.
 *
 * @param path Path to the file to open.
 * @param mode File open mode (e.g., "r" for read, "w" for write).
 * @return Pointer to the opened FILE object.
 */
FILE* open_file(const char*, const char*);

int validate_dataset_path(const char *, const char**);

/**
 * @brief Writes a set of attributes to an errors file in CSV format.
 *
 * Each attribute is enclosed in double quotes and separated by commas.
 * A newline is added at the end of each row.
 *
 * @param errors_file Pointer to the FILE object where errors are written.
 * @param attributes Array of strings representing the attributes.
 * @param size_attributes Number of attributes in the array.
 */
void write_to_errors_file(FILE*, char**, int);

/**
 * @brief Concatenates a directory path and filename to create a full file path.
 *
 * Allocates memory for the resulting string. Caller is responsible for freeing it.
 *
 * @param directory_path Path to the directory.
 * @param filename Name of the file.
 * @return Newly allocated string containing the full path, or NULL if input is invalid.
 */
char* create_file_path(const char*, const char*);

/**
 * @brief Creates a results file path for a specific command number.
 *
 * The resulting string follows the format: "<directory_path>/command<n>_output.txt".
 * Allocates memory for the string; caller must free it.
 *
 * @param directory_path Path to the results directory.
 * @param n_command Command number used to generate the filename.
 * @return Newly allocated string containing the file path.
 */
char* create_results_file_path(const char*, int);

/**
 * @brief Compare two text files line by line.
 *
 * Compares the contents of two files until a difference or end-of-file
 * is reached. On a mismatch, the differing lines are copied into the
 * provided buffers.
 *
 * @param filename1 Path to the actual output file.
 * @param filename2 Path to the expected output file.
 * @param actual    Output buffer for the first mismatching line from filename1.
 * @param expected  Output buffer for the first mismatching line from filename2.
 *
 * @return 1 if files are identical, 0 if they differ, or -1 if a file could not be opened.
 *
 * @note The caller must provide writable buffers of at least 16384 bytes
 *       for @p actual and @p expected.
 */
int compare_files(char[], char[],
                  char**, char**);

#endif