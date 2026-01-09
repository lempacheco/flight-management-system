#ifndef QUERY2_H
#define QUERY2_H

#include "../models/aircraft.h"
#include "../database/aircraft_manager.h"

/**
 * @brief Auxiliary structure used to store the Top-N aircrafts.
 *
 *Maintains a sorted list (by descending number of flights and
 *          ascending aircraft identifier) of at most N aircrafts.
 */
typedef struct topn TopN;

/**
 * @brief Executes Query 2.
 *
 *Retrieves the top N aircrafts with the highest number of flights.
 *          Only aircrafts with at least one flight are considered. If a
 *          manufacturer filter is provided, only aircrafts matching that
 *          manufacturer are included. The result is ordered by descending
 *          flight count and ascending aircraft identifier.
 *
 * @param aircraft_manager Pointer to the AircraftManager.
 * @param n Maximum number of aircrafts to return.
 * @param manufacturer Manufacturer filter (NULL to include all).
 * @param len Output parameter with the number of results returned.
 * @param result_aircrafts Output array of pointers to Aircraft structures.
 * @param result_flight_counts Output array with the corresponding flight counts.
 */
void query2(AircraftManager*, int, char*, int*, Aircraft***, int**);

/**
 * @brief Compares two aircrafts for Query 2 ordering.
 *
 *Aircrafts are ordered primarily by descending number of flights.
 *          In case of a tie, they are ordered lexicographically by their
 *          identifier in ascending order.
 *
 * @param a Pointer to the first Aircraft.
 * @param b Pointer to the second Aircraft.
 *
 * @return Negative value if a should come before b, positive if b should
 *         come before a, or zero if they are considered equal.
 */
int aircraft_cmp(Aircraft*, Aircraft*);

/**
 * @brief Inserts an aircraft into the Top-N structure.
 *
 *Inserts the given aircraft into the TopN structure while
 *          maintaining the ordering defined by aircraft_cmp(). If the
 *          structure already contains N elements, the aircraft is only
 *          inserted if it ranks higher than the current last element.
 *
 * @param topn Pointer to the TopN structure.
 * @param a Pointer to the Aircraft to be inserted.
 */
void insert_topN(TopN*, Aircraft*);

#endif
