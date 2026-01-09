#ifndef PASSENGERS_MANAGER_H
#define PASSENGERS_MANAGER_H

#include "utils/date.h"

typedef struct passengersmanager PassengersManager;

/**
 * @brief Creates and initializes a new PassengersManager.
 *
 * @return Pointer to a new PassengersManager instance.
 */
PassengersManager *createPassengersManager();

/**
 * @brief Adds a passenger to the manager.
 *
 * @param m Pointer to the PassengersManager.
 * @param doc Passenger document number.
 * @param fn Passenger first name.
 * @param ln Passenger last name.
 * @param dob Passenger date of birth.
 * @param nat Passenger nationality.
 * @param gender Passenger gender.
 */
void addPassengers(PassengersManager *m,
                   char *doc,
                   char *fn,
                   char *ln,
                   char *dob,
                   char *nat,
                   char *gender);

/**
 * @brief Checks if a passenger exists in the manager.
 *
 * @param p Pointer to the PassengersManager.
 * @param documentNumber Passenger document number.
 * @return 1 if the passenger exists, 0 otherwise.
 */
int existsPassengers(PassengersManager *p, char *documentNumber);

/**
 * @brief Frees all memory associated with the PassengersManager.
 *
 * @param p Pointer to the PassengersManager to destroy.
 */
void destroyPassengersManager(PassengersManager *p);

/**
 * @brief Registers an airport for a given nationality.
 *
 * @param p Pointer to the PassengersManager.
 * @param nationality Passenger nationality.
 * @param airportCode Airport code.
 */
void addAirportToNationality(PassengersManager *p,
                             char *nationality,
                             char *airportCode);

/**
 * @brief Retrieves the most common airports for a given nationality.
 *
 * @param p Pointer to the PassengersManager.
 * @param nationality Nationality to analyze.
 * @param codes Output array of airport codes.
 * @param counts Output array of occurrence counts.
 * @param n Output number of distinct airports.
 */
void mostCommonAirport(PassengersManager *p,
                       const char *nationality,
                       char ***codes,
                       int **counts,
                       int *n);

/**
 * @brief Updates the Top 10 passengers ranking.
 *
 * @param pm Pointer to the PassengersManager.
 * @param documentNumber Passenger document number.
 * @param price Flight price.
 * @param departure Departure date of the flight.
 */
void setTop10(PassengersManager *pm,
              const char *documentNumber,
              double price,
              Date *departure);

/**
 * @brief Retrieves the Top 10 passengers for a given week.
 *
 * @param pm Pointer to the PassengersManager.
 * @param current Reference date.
 * @param top10 Output array with the Top 10 passengers.
 */
void getTop10(PassengersManager *pm,
              Date *current,
              char **top10);

/**
 * @brief Gets the nationality of a passenger by its document number.
 *
 * @param m Pointer to the PassengersManager.
 * @param doc Passenger document number.
 * @return A duplicated string containing the nationality. Must be freed by the caller.
 */
char *getPassengerManagerNationality(PassengersManager *m, char *doc);

/**
 * @brief Gets the first name of a passenger by its document number.
 *
 * @param m Pointer to the PassengersManager.
 * @param doc Passenger document number.
 * @return A duplicated string containing the first name. Must be freed by the caller.
 */
char *getPassengerManagerFirstName(PassengersManager *m, char *doc);

/**
 * @brief Gets the last name of a passenger by its document number.
 *
 * @param m Pointer to the PassengersManager.
 * @param doc Passenger document number.
 * @return A duplicated string containing the last name. Must be freed by the caller.
 */
char *getPassengerManagerLastName(PassengersManager *m, char *doc);

/**
 * @brief Gets the date of birth of a passenger by its document number.
 *
 * @param m Pointer to the PassengersManager.
 * @param doc Passenger document number.
 * @return A duplicated string containing the date of birth. Must be freed by the caller.
 */
char *getPassengerManagerDob(PassengersManager *m, char *doc);

/**
 * @brief Retrieves the earliest week present in passenger Top 10 data.
 *
 * @param passengers Pointer to the PassengersManager.
 * @return Pointer to a Date representing the earliest week.
 */
Date *get_earliest_passenger_week(PassengersManager *passengers);

/**
 * @brief Retrieves the latest week present in passenger Top 10 data.
 *
 * @param passengers Pointer to the PassengersManager.
 * @return Pointer to a Date representing the latest week.
 */
Date *get_latest_passenger_week(PassengersManager *passengers);

#endif