#ifndef DATAS_H
#define DATAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int datetime_to_day_since_epoch(char *dt);

/**
 * @brief Extracts the year from a date or datetime string.
 *
 * Parses the first four characters of the given string and converts
 *          them into an integer representing the year. The function assumes
 *          the string starts with a valid year in the format YYYY.
 *
 * @param value Date or datetime string.
 * @return Year extracted from the string.
 */
int get_year(char value[]);

/**
 * @brief Extracts the month from a date or datetime string.
 *
 * Extracts the month component from a string formatted as
 *          YYYY-MM-DD or YYYY-MM-DD HH:MM. If the string only contains
 *          the year (length 4), the function returns 0.
 *
 * @param value Date or datetime string.
 * @return Month value (1–12), or 0 if not present.
 */
int get_month(char value[]);

/**
 * @brief Extracts the day from a date or datetime string.
 *
 * Extracts the day component from a string formatted as
 *          YYYY-MM-DD or YYYY-MM-DD HH:MM. If the string only contains
 *          the year, the function returns 0.
 *
 * @param value Date or datetime string.
 * @return Day of the month (1–31), or 0 if not present.
 */
int get_day(char value[]);

/**
 * @brief Extracts the hour from a datetime string.
 *
 * Extracts the hour component from a string formatted as
 *          YYYY-MM-DD HH:MM. If the string is not a full datetime
 *          (length different from 16), the function returns 0.
 *
 * @param value Datetime string.
 * @return Hour value (0–23), or 0 if not present.
 */
int get_hour(char value[]);

/**
 * @brief Extracts the minute from a datetime string.
 *
 * Extracts the minute component from a string formatted as
 *          YYYY-MM-DD HH:MM. If the string is not a full datetime
 *          (length different from 16), the function returns 0.
 *
 * @param value Datetime string.
 * @return Minute value (0–59), or 0 if not present.
 */
int get_minute(char value[]);

/**
 * @brief Compares two date or datetime strings.
 *
 * Compares two strings representing dates or datetimes and determines
 *          which one is more recent. The comparison is performed progressively
 *          by year, month, day, hour and minute, depending on the level of
 *          detail present in the strings.
 *
 * @param d1 First date or datetime string.
 * @param d2 Second date or datetime string.
 *
 * @return 1 if d1 is more recent than d2, -1 if d2 is more recent than d1,
 *         or 0 if both represent the same moment or cannot be further compared.
 */
int datetime_cmp(char d1[], char d2[]);

/**
 * @brief Converts a date or datetime into a total number of minutes.
 *
 * «Converts a date or datetime string into a numeric representation
 *          in minutes using an approximate conversion (fixed 30-day months
 *          and 365-day years). This representation is useful for computing
 *          time differences.
 *
 * @param d Date or datetime string.
 * @return Total number of minutes, or -1 if the input is NULL.
 */
long long int datetime_to_minutes(char d[]);

/**
 * @brief Computes the absolute difference between two datetimes in minutes.
 *
 * Calculates the absolute difference in minutes between two date or
 *          datetime strings by converting both to minutes and computing the
 *          absolute difference.
 *
 * @param d1 First date or datetime string.
 * @param d2 Second date or datetime string.
 * @return Absolute difference between the two datetimes in minutes.
 */
int datetime_diff(char d1[], char d2[]);

#endif
