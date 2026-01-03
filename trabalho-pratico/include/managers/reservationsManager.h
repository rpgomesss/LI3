#ifndef RESERVATIONMANAGER_H
#define RESERVATIONMANAGER_H

#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "managers/passengersManager.h"
#include "managers/reservationsManager.h"

/**
 * @file reservationUpdater.h
 * @brief Helper functions to update system state when processing reservations.
 *
 * This module acts as a coordination layer between managers.
 * It does NOT own data, nor store state. It only queries managers
 * and forwards updates to the appropriate components.
 *
 * Responsibilities:
 *  - Update airport arrival/departure counts (Q1)
 *  - Update passenger nationality destination statistics (Q6)
 *  - Update passenger Top10 statistics (Q4)
 *
 * IMPORTANT:
 *  - All memory returned by getters is assumed to be owned by the caller
 *    unless otherwise specified by the respective manager.
 *  - Flights that are CANCELLED should be filtered at the FlightManager level.
 */

/**
 * @brief Processes a new reservation and updates all dependent structures.
 *
 * This function centralizes all updates triggered by a reservation:
 *
 *  - Q1: arrival/departure counts for involved flights
 *  - Q4: passenger Top10 statistics (duration / spending)
 *  - Q6: nationality → destination airport statistics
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