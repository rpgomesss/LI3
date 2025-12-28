#ifndef AIRPORTS_MANAGER_H
#define AIRPORTS_MANAGER_H

#include "entities/airports.h"

typedef struct airportsManager AirportsManager;

/**
 * @brief Creates a new airports manager.
 * 
 * @return A pointer to the newly created airports manager.
 */
AirportsManager* createAirportsManager();

/**
 * @brief Inserts an airport into the manager.
 * 
 * @param t Pointer to the airports manager.
 * @param code Airport code.
 * @param name Airport name.
 * @param city Airport city.
 * @param country Airport country.
 * @param latitude Airport latitude.
 * @param longitude Airport longitude.
 * @param icao Airport ICAO code.
 * @param type Airport type.
 */
void insertAirport(AirportsManager *t, char *code, char *name, char *city, 
    char *country, double latitude, double longitude, char *icao, char *type);

/**
 * @brief Searches for an airport in the manager.
 * 
 * @param t Pointer to the airports manager.
 * @param key Airport code to search.
 * @return A string with airport attributes or NULL if not found.
 */
char* searchAirport(AirportsManager *t, const char *key);

/**
 * @brief Destroys the airports manager.
 * 
 * @param t Pointer to the airports manager.
 */
void destroyAirportsManager(AirportsManager *t);

#endif