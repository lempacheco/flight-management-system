#ifndef DATETIME_VALIDATION_H
#define DATETIME_VALIDATION_H

#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "../../include/models/datetime.h"

int validate_datetime(const char *s, int* today);

/**
 * @brief Validates a string that represents a date or date and hour.
 *
 * The value is considered valid if it uses one of these formats:
 * - "YYYY"
 * - "YYYY-MM-DD"
 * - "YYYY-MM-DD HH:MM"
 *
 * The function also verifies:
 * - If all the caracters are in the right spot;
 * - If the numeric values are in the valid interval;
 * - if the date/hour Is'nt higher than the current date.
 *
 * @param value String that represents the date or date and hour.
 * @param value Integer that represents the current date.
 * @return 1 if valid, 0 otherwise.
 */
int validate_datetime(const char *s, int* today);


#endif
