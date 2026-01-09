#ifndef RESERVATIONMANAGER_H
#define RESERVATIONMANAGER_H

#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "managers/passengersManager.h"
#include "managers/reservationsManager.h"

/**
 * @file reservationUpdater.h
 * @brief Helper functions to update system state when processing reservations.
 */

/**
 * @brief Processes a new reservation and updates all dependent structures.
 *
 * This function centralizes all updates triggered by a reservation:
 *
 *  - Q1: arrival/departure counts for involved flights
 *  - Q4: passenger Top 10 statistics
 *  - Q6: destination airport statistics by nationality
 *
 * Supports reservations with one or two flights (connecting flights).
 *
 * @param flights         Pointer to the FlightManager.
 * @param airports        Pointer to the AirportsManager.
 * @param passengers      Pointer to the PassengerManager.
 * @param flight_id1      First flight identifier (mandatory).
 * @param flight_id2      Second flight identifier (optional, may be NULL).
 * @param documentnumber  Passenger document number.
 * @param price           Reservation price.
 *
 * @note The departure date used for Top10 is retrieved from the second flight
 *       if it exists, otherwise from the first flight.
 */
void newReservation(FlightsManager* flights,
                    AirportsManager* airports,
                    PassengersManager* passengers,
                    char* flight_id1,
                    char* flight_id2,
                    char* documentnumber,
                    char* price);

#endif