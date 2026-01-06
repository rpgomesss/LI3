#ifndef PASSENGERSMANAGER_H
#define PASSENGERSMANAGER_H

#include <glib.h>
#include "utils/date.h"

typedef struct passengersmanager PassengersManager;

/**
 * @brief Creates a new hash table for storing passenger document numbers.
 *
 * Keys are duplicated strings and values are set to NULL.
 *
 * @return Pointer to a newly created GHashTable.
 */
GHashTable *createHashTablePassengers();

/**
 * @brief Destroys the passenger hash table and frees all keys.
 *
 * @param t Hash table to destroy.
 */
void destroyHashTablePassengers(GHashTable *t);

/**
 * @brief Adds a passenger to the hash table.
 *
 * The document number is duplicated internally.
 *
 * @param t Hash table where the passenger will be inserted.
 * @param documentNumber Passenger document number.
 */
void addPassengers(GHashTable *t, const char *documentNumber);

/**
 * @brief Checks if a passenger exists in the hash table.
 *
 * @param t Hash table to search.
 * @param documentNumber Passenger document number to check.
 * @return 1 if passenger exists, 0 otherwise.
 */
int existsPassengers(GHashTable *t, const char *documentNumber);




typedef struct passengersmanager PassengersManager;

PassengersManager *createPassengersManager();

void addPassengers(PassengersManager *m, char *doc, char *fn, char *ln, char *dob, char *nat, char gender);

int existsPassengers(PassengersManager *p, char *documentNumber);

void destroyPassengersManager(PassengersManager *p);

//void freeNationalityData(NationalityData *data);

void addAirportToNationality(PassengersManager *p, char *nationality, char *airportCode);

void mostCommonAirport(PassengersManager *p, const char *nationality, char ***codes, int **counts, int *n);

void setTop10(PassengersManager *pm, const char *documentNumber, double price,  Date* departure);

void getTop10(PassengersManager *pm, Date* current, char **top10);

#endif