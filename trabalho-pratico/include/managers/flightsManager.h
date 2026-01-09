#ifndef FLIGHTSMANAGER_H
#define FLIGHTSMANAGER_H

#include "entities/flights.h"
#include "managers/aircraftsManager.h"
#include "utils/status.h"
#include "utils/datetime.h"
#include "utils/date.h"

/**
 * @file flightsManager.h
 * @brief Flights management module.
 *
 * This module provides the FlightsManager abstract data type, responsible
 * for storing, managing, and querying flight information. It supports
 * operations such as flight insertion, lookup, statistics computation,
 * and aggregated queries over flight data.
 */

/**
 * @brief Opaque structure representing a flights manager.
 *
 * The internal structure stores flights indexed by ID, departure statistics
 * grouped by date and airport, and airline delay statistics.
 */
typedef struct flightsmanager FlightsManager;

/**
 * @brief Creates and initializes a new FlightsManager.
 *
 * Allocates all internal data structures required to store flights,
 * departure statistics, and airline delay statistics.
 *
 * @return Pointer to a newly allocated FlightsManager, or NULL on failure.
 */
FlightsManager* createFlightsManager();

/**
 * @brief Frees all memory associated with a FlightsManager.
 *
 * Destroys all stored flights, internal data structures, and statistics.
 *
 * @param m Pointer to the FlightsManager to be freed.
 */
void freeFlightsManager(FlightsManager* m);

/**
 * @brief Inserts a new flight into the FlightsManager.
 *
 * Creates a Flight entity and stores it internally. Updates aircraft
 * statistics, departure counts per airport and date, and airline delay
 * statistics when applicable.
 *
 * Cancelled flights are excluded from departure and aircraft statistics.
 *
 * @param m Pointer to the FlightsManager.
 * @param am Pointer to the AircraftsManager (may be NULL).
 * @param id Flight identifier.
 * @param actual_departure Actual departure datetime.
 * @param departure Scheduled departure datetime.
 * @param arrival Scheduled arrival datetime.
 * @param origin Origin airport code.
 * @param destination Destination airport code.
 * @param aircraft Aircraft identifier.
 * @param airline Airline name.
 * @param status Flight status.
 * @param gate Gate number.
 */
void newFlight(FlightsManager* m,
               AircraftsManager* am,
               char* id,
               Datetime* actual_departure,
               Datetime* departure,
               Datetime* arrival,
               char* origin,
               char* destination,
               char* aircraft,
               char* airline,
               Status* status,
               int gate);

/**
 * @brief Checks whether a flight exists.
 *
 * @param m Pointer to the FlightsManager.
 * @param flight_id Flight identifier.
 *
 * @return 1 if the flight exists, 0 otherwise.
 */
int existsFlight(FlightsManager* m, char* flight_id);

/**
 * @brief Retrieves the departure date of a flight.
 *
 * The returned Date is dynamically allocated and must be freed
 * by the caller.
 *
 * @param flights Pointer to the FlightsManager.
 * @param flight_id Flight identifier.
 *
 * @return Pointer to a Date structure, or NULL if not found.
 */
Date* getFlightDeparture(FlightsManager* flights, char* flight_id);

/**
 * @brief Retrieves the origin airport of a flight.
 *
 * The returned string is dynamically allocated and must be freed
 * by the caller.
 *
 * @param m Pointer to the FlightsManager.
 * @param flight_id Flight identifier.
 *
 * @return Newly allocated origin airport code, or NULL if not found.
 */
char* getFlightOrigin(FlightsManager* m, const char* flight_id);

/**
 * @brief Retrieves the destination airport of a flight.
 *
 * The returned string is dynamically allocated and must be freed
 * by the caller.
 *
 * @param m Pointer to the FlightsManager.
 * @param flight_id Flight identifier.
 *
 * @return Newly allocated destination airport code, or NULL if not found.
 */
char* getFlightDestination(FlightsManager* m, const char* flight_id);

/**
 * @brief Retrieves the status of a flight.
 *
 * The returned pointer refers to internal data and must NOT be freed
 * by the caller.
 *
 * @param m Pointer to the FlightsManager.
 * @param flight_id Flight identifier.
 *
 * @return Pointer to the flight Status, or NULL if not found.
 */
Status* getFlightStatus(FlightsManager* m, const char* flight_id);

/**
 * @brief Checks whether two flights are connected.
 *
 * Two flights are considered connected if the destination airport
 * of the first flight matches the origin airport of the second flight.
 *
 * @param m Pointer to the FlightsManager.
 * @param flight_id1 Identifier of the first flight.
 * @param flight_id2 Identifier of the second flight.
 *
 * @return 1 if the flights are connected, 0 otherwise.
 */
int connectedFlights(FlightsManager* m, char* flight_id1, char* flight_id2);

/**
 * @brief Computes the airport with the highest number of departures
 *        within a given date interval.
 *
 * The interval is inclusive and dates must be provided in ISO format
 * (YYYY-MM-DD).
 *
 * @param m Pointer to the FlightsManager.
 * @param begin Begin date (inclusive, ISO format).
 * @param end End date (inclusive, ISO format).
 * @param out_code Output buffer to store the airport code.
 * @param out_count Output variable to store the number of departures.
 *
 * @return 1 if a result was found, 0 otherwise.
 */
int getTopAirportByDepartures(FlightsManager* m,
                             const char* begin,
                             const char* end,
                             char* out_code,
                             int* out_count);

/**
 * @brief Finalizes airline delay statistics.
 *
 * Computes the average delay per airline, sorts the results in descending
 * order of average delay, and prepares the data for indexed access.
 *
 * This function must be called after all flights have been inserted.
 *
 * @param m Pointer to the FlightsManager.
 */
void finalizeAirlineStats(FlightsManager* m);

/**
 * @brief Returns the number of airlines with delay statistics.
 *
 * @param fm Pointer to the FlightsManager.
 *
 * @return Number of airlines in the statistics list.
 */
int airlineStatsSize(FlightsManager* fm);

/**
 * @brief Retrieves the airline name at a given statistics index.
 *
 * @param fm Pointer to the FlightsManager.
 * @param index Index in the statistics list.
 *
 * @return Airline name, or NULL if index is invalid.
 */
const char* getFlightsManagerAirline(FlightsManager* fm, int index);

/**
 * @brief Retrieves the number of delayed flights for an airline.
 *
 * @param fm Pointer to the FlightsManager.
 * @param index Index in the statistics list.
 *
 * @return Number of delayed flights, or 0 if index is invalid.
 */
int getFlightsManagerDelayedCount(FlightsManager* fm, int index);

/**
 * @brief Retrieves the average delay (in minutes) for an airline.
 *
 * @param fm Pointer to the FlightsManager.
 * @param index Index in the statistics list.
 *
 * @return Average delay in minutes, or 0.0 if index is invalid.
 */
double getFlightsManagerAvgDelay(FlightsManager* fm, int index);

#endif
