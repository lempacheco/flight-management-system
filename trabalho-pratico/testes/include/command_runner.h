#ifndef COMMAND_RUNNER_H
#define COMMAND_RUNNER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../../include/modes/batch.h"

int compare_files(char[], char[]);
void run_commands(char**);

#endif