#ifndef TESTS_H
#define TESTS_H
#include <glib.h>

#include "managers/flightsManager.h"
#include "managers/airportsManager.h"


/**
 * @brief Measures the execution time of queries from a file.
 * @param times Array of doubles where times[i] will store the total time
 *              for query number i+1. Must have at least 6 elements.
 * @param queries_file Path to the file containing the queries.
 * @param catalog Pointer to a Catalog object.
 */
void queriesTime(double *times, const char *queries_file, Catalog *catalog);


#endif