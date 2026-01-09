#ifndef COMMAND_RUNNER_H
#define COMMAND_RUNNER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../../include/modes/batch.h"

/**
 * @brief Execute a batch of commands using selected command-line arguments.
 *
 * This function extracts the program name, dataset path, and input file
 * from the provided argument vector and passes them to the batch()
 * execution routine.
 *
 * Internally, it builds a new argument array containing:
 *  - argv[0] : program name
 *  - argv[1] : dataset directory
 *  - argv[3] : input file
 *
 * All allocated memory is released before the function returns.
 *
 * @param argv Argument vector provided to the test runner.
 */
void run_commands(char** argv);


#endif