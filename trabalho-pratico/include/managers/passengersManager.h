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

typedef struct passengersmanager PassengersManager;

PassengersManager *createPassengersManager();

void addPassengers(PassengersManager *m, char *doc, char *fn, char *ln, char *dob, char *nat, char* gender);

int existsPassengers(PassengersManager *p, char *documentNumber);

void destroyPassengersManager(PassengersManager *p);

//void freeNationalityData(NationalityData *data);

void addAirportToNationality(PassengersManager *p, char *nationality, char *airportCode);

void mostCommonAirport(PassengersManager *p, const char *nationality, char ***codes, int **counts, int *n);

void setTop10(PassengersManager *pm, const char *documentNumber, double price,  Date* departure);

void getTop10(PassengersManager *pm, Date* current, char **top10);

char* getPassengerManagerNationality(PassengersManager* m, char *doc);

char* getPassengerManagerFirstName(PassengersManager* m, char *doc);

char* getPassengerManagerLastName(PassengersManager* m, char *doc);

char* getPassengerManagerDob(PassengersManager* m, char *doc);

Date* get_earliest_passenger_week(PassengersManager* passengers);

Date* get_latest_passenger_week(PassengersManager* passengers);

#endif