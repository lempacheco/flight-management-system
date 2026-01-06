#ifndef QUERY4_H
#define QUERY4_H

#include <glib.h>
#include "time.h"
#include "../loader/loader.h"

/**
 * @brief Stores the total amount spent by a passenger.
 *
 *This structure associates a passenger (identified by document
 *          number) with the total amount of money spent in a given context,
 *          typically within a specific week.
 */
typedef struct passengerspent{
    char* doc;   /**< Passenger document number */
    float total; /**< Total amount spent by the passenger */
} PassengerSpent;

/**
 * @brief Represents a Top-10 ranking of passengers by spending.
 *
 *This structure maintains a sorted list (descending by total
 *          spending, ascending by document number on ties) of up to
 *          10 passengers. It is used to compute weekly Top-10 rankings.
 */
typedef struct top10{
    PassengerSpent items[10]; /**< Array of Top-10 passenger entries */
    int size;                 /**< Current number of elements stored */
} Top10;

/**
 * @brief Inserts a passenger into a Top-10 ranking.
 *
 *Attempts to insert a passenger (document number and total spent)
 *          into the Top-10 structure. The list is kept sorted by:
 *          1) descending total spent;
 *          2) ascending document number in case of ties.
 *          If the Top-10 already contains 10 elements, the new passenger
 *          is only inserted if it ranks higher than the current last entry.
 *
 * @param top Pointer to the Top-10 structure.
 * @param doc Passenger document number.
 * @param total Total amount spent by the passenger.
 */
void insert_top10(Top10* top, char* doc, float total);

/**
 * @brief Converts a date string to an integer key.
 *
 *Converts a date in the format "YYYY-MM-DD" into an integer
 *          of the form YYYYMMDD. This representation allows efficient
 *          chronological comparisons using integer arithmetic.
 *
 * @param d Date string in the format "YYYY-MM-DD".
 *
 * @return Integer representation of the date (YYYYMMDD), or 0 if invalid.
 */
int date_to_key(char d[]);

/**
 * @brief Converts a week string to an integer date key.
 *
 *Parses a string representing the first day of a week
 *          (Sunday) in the format "YYYY-MM-DD" and converts it into
 *          an integer key (YYYYMMDD). Used to compare weeks against
 *          date filters.
 *
 * @param week Week start date string ("YYYY-MM-DD").
 *
 * @return Integer representation of the date (YYYYMMDD), or 0 if invalid.
 */
int week_string_to_key(const char *week);

/**
 * @brief Checks whether a week intersects a given date interval.
 *
 *Determines whether the time interval represented by a week
 *          (from Sunday to Saturday) intersects with the date interval
 *          [filter_d1, filter_d2]. If no filters are provided, all weeks
 *          are accepted.
 *
 * @param week Week start date ("YYYY-MM-DD").
 * @param filter_d1 Initial filter date ("YYYY-MM-DD").
 * @param filter_d2 Final filter date ("YYYY-MM-DD").
 *
 * @return 1 if the week intersects the filter interval, 0 otherwise.
 */
int cmp_week_with_filters(char* week, char filter_d1[], char filter_d2[]);

/**
 * @brief Executes Query 4.
 *
 *Determines which passenger appears most frequently in the
 *          weekly Top-10 rankings by total spending. For each week,
 *          the Top-10 passengers are computed (optionally filtered by
 *          a date interval). Each occurrence of a passenger in a weekly
 *          Top-10 increments a counter. The passenger with the highest
 *          count is returned. In case of a tie, the passenger with the
 *          lexicographically smaller document number is selected.
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @param passenger_manager Pointer to the PassengerManager.
 * @param fd1 Initial date filter ("YYYY-MM-DD"), or empty for no filter.
 * @param fd2 Final date filter ("YYYY-MM-DD"), or empty for no filter.
 * @param passenger_result Output parameter with the resulting Passenger.
 * @param count_top_10 Output parameter with the number of Top-10 appearances.
 */
void query4 (ReservationManager* reservation_manager, PassengerManager* passenger_manager, char fd1[], char fd2[], Passenger** passenger_result, int* count_top_10);

#endif