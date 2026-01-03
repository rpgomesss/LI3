#ifndef QUERIES_H
#define QUERIES_H

#include <glib.h>
#include "managers/flightsManager.h"
#include "managers/passengersManager.h"
#include "managers/airportsManager.h"

typedef struct queryresult1 QueryResult1;
typedef struct queryresult5line QueryResult5Line;
typedef struct queryresult5 QueryResult5;

void formatQuery1(QueryResult1* q1, char* output, int size, char separator);

void processOutput(char *output, int lineNum);

/**
 * @file queries.h
 * @brief Provides functions to process flight queries and write results to output files.
 *
 * This module defines the interface for handling queries on flights, airports,
 * and aircraft manufacturers. Each query returns a dynamically allocated string
 * which must be freed after use.
 */

/**
 * @brief Query 1: Get information related to a specific airport code.
 *
 * @param code Airport code to query.
 * @param airports GHashTable containing airport information.
 * @return Dynamically allocated string containing the query result. Must be freed by the caller.
 */
QueryResult1* query1(char *code, AirportsManager *t);

/**
 * @brief Query 2: Get top N aircraft optionally filtered by manufacturer.
 *
 * @param n Number of aircraft to return (as string).
 * @param manufacturer Optional manufacturer filter. Pass NULL if not used.
 * @param f Pointer to the FlightTable.
 * @param aircrafts GHashTable mapping aircraft codes to manufacturers.
 * @return Dynamically allocated string containing the query result. Must be freed by the caller.
 */
char* query2(char* n, char* manufacturer, FlightTable* f, GHashTable* aircrafts);

/**
 * @brief Query 3: Get flights between two dates.
 *
 * @param initial_date Start date string in "YYYY-MM-DD HH:MM" format.
 * @param final_date End date string in "YYYY-MM-DD HH:MM" format.
 * @param f Pointer to the FlightTable.
 * @param airports GHashTable containing airport information.
 * @return Dynamically allocated string containing the query result. Must be freed by the caller.
 */
char* query3(char* initial_date, char* final_date, FlightTable* f, AirportsManager* airports);


QueryResult5* query5(AirlineStatsManager *m, int N);

/**
 * @brief Processes a file containing multiple queries and writes results to output files.
 *
 * Each line of the file should start with a query number (1, 2, or 3) followed
 * by the required arguments. Results are written to the "resultados" directory,
 * with one file per query line.
 *
 * @param file Path to the input file containing queries.
 * @param f Pointer to the FlightTable.
 * @param airports GHashTable containing airport information.
 * @param aircrafts GHashTable mapping aircraft codes to manufacturers.
 */


typedef struct q2 Q2;

Q2 **query2(AircraftManager *am, int N, char *manufacturerFilter);

typedef struct q6 Q6;

Q6 *query6(PassengerManager *p, char *nationality);

void queries(char *file, FlightTable* f, AirportsManager* airports, GHashTable* aircrafts);


#endif
