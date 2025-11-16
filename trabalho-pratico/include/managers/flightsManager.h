#ifndef FLIGHTSMANAGER_H
#define FLIGHTSMANAGER_H

#include <stdlib.h>
#include "entities/flights.h"

typedef struct datetime Datetime;
typedef enum status Status;
typedef struct AircraftCount AircraftCount;
typedef struct flightTable FlightTable;

/**
 * @brief Creates an empty flight table.
 * 
 * @return Pointer to a newly allocated FlightTable. NULL if allocation fails.
 */
FlightTable* createFlightTable();

/**
 * @brief Frees all memory used by a FlightTable, including flights and aircrafts.
 * 
 * @param t Pointer to the FlightTable to destroy.
 */
void destroyFlightTable(FlightTable *t);

/**
 * @brief Finds all flight origins between two dates.
 * 
 * @param t Pointer to the FlightTable.
 * @param start Start date (inclusive).
 * @param end End date (inclusive).
 * @param outCount Pointer to store the number of results.
 * @return Array of strings with flight origins. NULL if none found or on error.
 *         Caller is responsible for freeing the returned array and its strings.
 */
char** findFlightsBetween(FlightTable *t, Datetime start, Datetime end, size_t *outCount);

/**
 * @brief Creates a new flight and inserts it into the FlightTable.
 * 
 * @param t Pointer to the FlightTable.
 * @param id Flight identifier.
 * @param departure Actual departure time.
 * @param arrival Arrival time.
 * @param origin Flight origin airport code.
 * @param destination Flight destination airport code.
 * @param aircraft Aircraft code.
 * @param airline Airline code.
 * @param tracking_url Tracking URL for the flight.
 * @param status Flight status.
 * @param gate Gate number.
 */
void newFlight(FlightTable* t, char* id, Datetime departure, Datetime arrival,
               char* origin, char* destination,
               char* aircraft, char* airline,
               char* tracking_url, Status status, int gate);

/**
 * @brief Adds multiple aircrafts and their counts to a FlightTable.
 * 
 * @param t Pointer to the FlightTable.
 * @param codes Array of aircraft codes.
 * @param counts Array of aircraft counts corresponding to codes.
 * @param n Number of aircrafts to add.
 */
void addAircrafts(FlightTable *t, char **codes, int *counts, int n);

/**
 * @brief Returns a copy of the list of aircrafts and their counts.
 * 
 * @param t Pointer to the FlightTable.
 * @param outCount Pointer to store the number of aircrafts returned.
 * @return Newly allocated array of AircraftCount. NULL if none or on error.
 *         Caller must free each string and the array using freeAircrafts().
 */
AircraftCount* getAircrafts(FlightTable *t, size_t *outCount);

/**
 * @brief Returns a copy of the first n aircrafts from the table.
 * 
 * @param t Pointer to the FlightTable.
 * @param n Number of aircrafts to return.
 * @param outCount Pointer to store the actual number returned.
 * @return Newly allocated array of AircraftCount. NULL if none or on error.
 *         Caller must free each string and the array using freeAircrafts().
 */
AircraftCount* getFirstAircrafts(FlightTable *t, int n, size_t *outCount);

/**
 * @brief Frees an array of AircraftCount previously returned by getAircrafts or getFirstAircrafts.
 * 
 * @param ac Pointer to the array to free.
 * @param count Number of elements in the array.
 */
void freeAircrafts(AircraftCount *ac, size_t count);

/**
 * @brief Checks if a flight with the given ID exists.
 * 
 * @param t Pointer to the FlightTable.
 * @param flight_id Flight identifier.
 * @return 1 if exists, 0 otherwise.
 */
int existsFlight(FlightTable *t, char *flight_id);

/**
 * @brief Checks if two flights are connected (destination of first = origin of second).
 * 
 * @param t Pointer to the FlightTable.
 * @param id1 First flight ID.
 * @param id2 Second flight ID.
 * @return 1 if connected, 0 otherwise.
 */
int conectedFlights(FlightTable *t, char *id1, char *id2);

/**
 * @brief Increments the count of a specific aircraft in a hash table.
 * 
 * @param ht Hash table mapping aircraft codes to counts.
 * @param aircraft Aircraft code.
 */
void incrementAircraftCount(GHashTable *ht, const char *aircraft);

/**
 * @brief Fills the FlightTable's aircraft array from a hash table of counts.
 * 
 * @param table Pointer to the FlightTable.
 * @param ht Hash table mapping aircraft codes to counts.
 */
void fillAircraftCounts(FlightTable *table, GHashTable *ht);

/**
 * @brief Frees a hash table containing aircraft counts.
 * 
 * @param ht Pointer to the GHashTable.
 */
void freeAircraftCountHash(GHashTable *ht);

/**
 * @brief Retrieves the aircraft code at a specific index in an AircraftCount array.
 * 
 * @param ac Pointer to the AircraftCount array.
 * @param index Index of the aircraft.
 * @return Aircraft code string. Do not free.
 */
char* getAircraftId(AircraftCount *ac, size_t index);

/**
 * @brief Retrieves the count of a specific aircraft in an AircraftCount array.
 * 
 * @param ac Pointer to the AircraftCount array.
 * @param index Index of the aircraft.
 * @return Number of aircrafts at the given index.
 */
int getAircraftCountValue(AircraftCount *ac, size_t index);

#endif
