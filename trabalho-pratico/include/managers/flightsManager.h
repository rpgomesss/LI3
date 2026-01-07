#ifndef FLIGHTS_MANAGER_H
#define FLIGHTS_MANAGER_H

#include <glib.h>
#include "entities/flights.h"
#include "managers/aircraftsManager.h"
#include "utils/status.h"
#include "utils/datetime.h"
#include "utils/date.h"

/**
 * @file flightsManager.h
 * @brief Flight manager responsible for storing flights and supporting flight-related queries.
 *
 * This module owns all Flight objects and maintains auxiliary data structures
 * to efficiently answer queries:
 *
 *  - Q3: Airport with most departures in a date range
 *  - Q5: Airline delay statistics (average delay per airline)
 *
 * The manager is optimized for large datasets (millions of flights),
 * using GLib hash tables and trees.
 */

/* ------------------------------------------------------------------------- */
/* Opaque types                                                               */
/* ------------------------------------------------------------------------- */

/**
 * @brief Opaque type representing the FlightManager.
 */
typedef struct flightsmanager FlightsManager;

/**
 * @brief Opaque type representing the AirlineStatsManager (Q5).
 */
typedef struct airlineStatsManager AirlineStatsManager;

/**
 * @brief Structure representing delay statistics for a single airline.
 *
 * This structure is immutable from the outside and should only be accessed
 * through the provided getter functions.
 */
typedef struct airlineStats AirlineStats;

/* ------------------------------------------------------------------------- */
/* FlightManager lifecycle                                                    */
/* ------------------------------------------------------------------------- */

/**
 * @brief Creates and initializes a new FlightManager.
 *
 * Allocates all internal data structures:
 *  - flight hash table
 *  - departure tree by day
 *  - airline delay statistics manager
 *
 * @return Pointer to the newly created FlightManager, or NULL on allocation failure.
 */
FlightsManager* createFlightsManager(void);

/**
 * @brief Frees all memory associated with a FlightManager.
 *
 * Destroys all internal data structures and owned Flight objects.
 *
 * @param m Pointer to the FlightManager to destroy.
 */
void freeFlightsManager(FlightsManager* m);

/* ------------------------------------------------------------------------- */
/* Flight insertion                                                           */
/* ------------------------------------------------------------------------- */

/**
 * @brief Creates and registers a new flight in the system.
 *
 * This function:
 *  - Allocates a new Flight
 *  - Inserts it into the internal flight hash table
 *  - Updates auxiliary structures for:
 *      - Q3 (departures by day)
 *      - Q5 (airline delay statistics)
 *
 * @param m                  Pointer to the FlightManager.
 * @param id                 Flight identifier.
 * @param actual_departure   Actual departure datetime.
 * @param departure          Scheduled departure datetime.
 * @param arrival            Scheduled arrival datetime.
 * @param origin              Origin airport code.
 * @param destination         Destination airport code.
 * @param aircraft            Aircraft identifier.
 * @param airline             Airline name.
 * @param tracking_url        Tracking URL.
 * @param status              Flight status.
 * @param gate                Gate number.
 */
void newFlight(FlightsManager* m,
               AircraftsManager *a,
               char* id,
               Datetime* actual_departure,
               Datetime* departure,
               Datetime* arrival,
               char* origin,
               char* destination,
               char* aircraft,
               char* airline,
               char* tracking_url,
               Status* status,
               int gate);

/* ------------------------------------------------------------------------- */
/* Q3 – Departures by airport                                                 */
/* ------------------------------------------------------------------------- */

/**
 * @brief Determines the airport with the highest number of departures
 *        within a given date range.
 *
 * Dates are inclusive and must be provided in ISO format (YYYY-MM-DD).
 * In case of a tie, the airport with the lexicographically smallest code
 * is selected.
 *
 * @param m         Pointer to the FlightManager.
 * @param begin     Start date (inclusive), format YYYY-MM-DD.
 * @param end       End date (inclusive), format YYYY-MM-DD.
 * @param out_code  Output buffer for airport code (must have space for at least 4 chars).
 * @param out_count Output integer where the departure count will be stored.
 *
 * @return 1 if a result was found, 0 otherwise.
 */
int getTopAirportByDepartures(FlightsManager* m,
                              const char* begin,
                              const char* end,
                              char* out_code,
                              int* out_count);

/* ------------------------------------------------------------------------- */
/* Q5 – Airline delay statistics                                              */
/* ------------------------------------------------------------------------- */

/**
 * @brief Finalizes airline delay statistics.
 *
 * Must be called after all flights have been loaded.
 *
 * @param fm Pointer to the FlightsManager.
 */
void finalizeAirlineStats(FlightsManager *fm);

/**
 * @brief Returns the number of airlines with delay statistics.
 *
 * @param fm Pointer to the FlightsManager.
 * @return Number of airlines.
 */
int airlineStatsSize(FlightsManager *fm);

/**
 * @brief Returns the airline identifier at a given position.
 *
 * @param fm     Pointer to the FlightsManager.
 * @param index  Index in the statistics structure.
 * @return Airline identifier string (owned by the manager, do NOT free).
 */
const char *getFlightsManagerAirline(FlightsManager *fm, int index);

/**
 * @brief Returns the number of delayed flights for an airline.
 *
 * @param fm     Pointer to the FlightsManager.
 * @param index  Index in the statistics structure.
 * @return Number of delayed flights.
 */
int getFlightsManagerDelayedCount(FlightsManager *fm, int index);

/**
 * @brief Returns the average delay (in minutes) for an airline.
 *
 * @param fm     Pointer to the FlightsManager.
 * @param index  Index in the statistics structure.
 * @return Average delay rounded to three decimal places.
 */
double getFlightsManagerAvgDelay(FlightsManager *fm, int index);


char* getFlightOrigin(FlightsManager* m, const char* flight_id);

char* getFlightDestination(FlightsManager* m, const char* flight_id);

Status* getFlightStatus(FlightsManager* m, const char* flight_id);

int existsFlight(FlightsManager* m, char* flight_id);

int connectedFlights(FlightsManager* m, char* flight_id1, char* flight_id2);

Date* getFlightDeparture(FlightsManager* flights, char* flight_id);

#endif /* FLIGHTS_MANAGER_H */
