#ifndef FLIGHTS_H
#define FLIGHTS_H

/**
 * @file flights.h
 * @brief Defines the Flight type and its associated getters and setters.
 * 
 * This module provides an opaque representation of a Flight and
 * functions to create, modify, and query flight information.
 */

typedef struct datetime Datetime;  /**< Opaque datetime type */
typedef enum status Status;        /**< Flight status type */
typedef struct flight Flight;      /**< Opaque flight type */

/**
 * @brief Allocates and initializes a new Flight object.
 * 
 * The flight is initialized with default values. Status is set to CANCELLED.
 * 
 * @return Pointer to the newly allocated Flight, or NULL if allocation fails.
 */
Flight* createFlight();

/**
 * @brief Frees the memory associated with a Flight.
 * 
 * @param f Pointer to the Flight to destroy.
 */
void destroyFlight(Flight* f);

/**
 * @brief Sets the flight identifier.
 * 
 * @param f Pointer to the Flight object.
 * @param fi Flight ID string (max 7 characters).
 */
void setFlightId(Flight *f, char* fi);

/**
 * @brief Sets the scheduled departure datetime.
 * 
 * @param f Pointer to the Flight object.
 * @param d Scheduled departure datetime.
 */
void setDeparture(Flight *f, Datetime d);

/**
 * @brief Sets the actual departure datetime.
 * 
 * @param f Pointer to the Flight object.
 * @param ad Actual departure datetime.
 */
void setActualDeparture(Flight *f, Datetime ad);

/**
 * @brief Sets the scheduled arrival datetime.
 * 
 * @param f Pointer to the Flight object.
 * @param a Scheduled arrival datetime.
 */
void setArrival(Flight *f, Datetime a);

/**
 * @brief Sets the actual arrival datetime.
 * 
 * @param f Pointer to the Flight object.
 * @param aa Actual arrival datetime.
 */
void setActualArrival(Flight *f, Datetime aa);

/**
 * @brief Sets the gate number for the flight.
 * 
 * @param f Pointer to the Flight object.
 * @param g Gate number.
 */
void setGate(Flight *f, int g);

/**
 * @brief Sets the flight status.
 * 
 * @param f Pointer to the Flight object.
 * @param s Status (ON_TIME, DELAYED, CANCELLED).
 */
void setStatus(Flight *f, Status s);

/**
 * @brief Sets the origin airport code.
 * 
 * @param f Pointer to the Flight object.
 * @param o Origin airport code string (3 characters).
 */
void setOrigin(Flight *f, char* o);

/**
 * @brief Sets the destination airport code.
 * 
 * @param f Pointer to the Flight object.
 * @param d Destination airport code string (3 characters).
 */
void setDestination(Flight *f, char* d);

/**
 * @brief Sets the aircraft code for the flight.
 * 
 * @param f Pointer to the Flight object.
 * @param a Aircraft code string (max 8 characters).
 */
void setAircraft(Flight *f, char* a);

/**
 * @brief Sets the airline name.
 * 
 * @param f Pointer to the Flight object.
 * @param a Airline name string.
 */
void setAirline(Flight *f, char *a);

/**
 * @brief Sets the tracking URL for the flight.
 * 
 * @param f Pointer to the Flight object.
 * @param url Tracking URL string.
 */
void setTrackingUrl(Flight *f, char *url);

/**
 * @brief Retrieves the flight identifier.
 * 
 * @param f Pointer to the Flight object.
 * @return A newly allocated string containing the flight ID. Must be freed by the caller.
 */
char* getFlightId(Flight* f);

/**
 * @brief Retrieves the scheduled departure datetime.
 * 
 * @param f Pointer to the Flight object.
 * @return Scheduled departure datetime.
 */
Datetime getDeparture(Flight* f);

/**
 * @brief Retrieves the actual departure datetime.
 * 
 * @param f Pointer to the Flight object.
 * @return Actual departure datetime.
 */
Datetime getActualDeparture(Flight* f);

/**
 * @brief Retrieves the scheduled arrival datetime.
 * 
 * @param f Pointer to the Flight object.
 * @return Scheduled arrival datetime.
 */
Datetime getArrival(Flight* f);

/**
 * @brief Retrieves the actual arrival datetime.
 * 
 * @param f Pointer to the Flight object.
 * @return Actual arrival datetime.
 */
Datetime getActualArrival(Flight* f);

/**
 * @brief Retrieves the gate number.
 * 
 * @param f Pointer to the Flight object.
 * @return Gate number.
 */
int getGate(Flight* f);

/**
 * @brief Retrieves the flight status.
 * 
 * @param f Pointer to the Flight object.
 * @return Flight status (ON_TIME, DELAYED, CANCELLED).
 */
Status getStatus(Flight* f);

/**
 * @brief Retrieves the origin airport code.
 * 
 * @param f Pointer to the Flight object.
 * @return A newly allocated string containing the origin airport code. Must be freed by the caller.
 */
char* getOrigin(Flight* f);

/**
 * @brief Retrieves the destination airport code.
 * 
 * @param f Pointer to the Flight object.
 * @return A newly allocated string containing the destination airport code. Must be freed by the caller.
 */
char* getDestination(Flight* f);

/**
 * @brief Retrieves the aircraft code.
 * 
 * @param f Pointer to the Flight object.
 * @return A newly allocated string containing the aircraft code. Must be freed by the caller.
 */
char* getAircraft(Flight* f);

/**
 * @brief Retrieves the airline name.
 * 
 * @param f Pointer to the Flight object.
 * @return A newly allocated string containing the airline name. Must be freed by the caller.
 */
char* getAirline(Flight* f);

/**
 * @brief Retrieves the tracking URL.
 * 
 * @param f Pointer to the Flight object.
 * @return A newly allocated string containing the tracking URL. Must be freed by the caller.
 */
char* getTrackingUrl(Flight* f);

#endif
