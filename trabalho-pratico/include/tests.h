#ifndef TESTS_H
#define TESTS_H
#include <glib.h>

#include "managers/flightsManager.h"
#include "managers/airportsManager.h"


/** 
 * @brief Executes all queries from a file and accumulates the execution time for each type.
 *
 * @param times  Array of size 3 where the execution times of queries 1, 2, and 3 are accumulated.
 * @param file   Path to the input file containing the queries.
 * @param f      FlightTable structure.
 * @param arprt  Airport hash table (GHashTable).
 * @param arcrf  Aircraft hash table (GHashTable). 
 */
void queriesTime(double *times, char *file, FlightTable* f, AirportsManager* arprt, GHashTable* arcrf);


#endif