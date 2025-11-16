#ifndef AIRPORTSMANAGER_H
#define AIRPORTSMANAGER_H

#include "entities/airports.h"
#include <glib.h>

/**
 * @brief Creates a new hash table to store airports using the airport code as the key. 
 * 
 * @return A pointer to the newly created hash table.
 */
GHashTable *createHashTableAirports();

/**
 * @brief Inserts a new airport into the hash table using its IATA code as the key.
 * 
 * @param t Pointer to the hash table.
 * @param code IATA code of the airport.
 * @param name Name of the airport.
 * @param city City where the airport is located.
 * @param country Country where the airport is located.
 * @param latitude Latitude of the airport's location.
 * @param longitude Longitude of the airport's location.
 * @param icao ICAO code of the airport.
 * @param type Type of the airport.
 */
void insertHashTableAirports(GHashTable *t, char *code, char *name, char *city, 
                        char *country, double latitude, double longitude, 
                        char *icao, char *type);

/**
 * @brief Searches for an airport in the hash table by its IATA code and returns its attributes as a string.
 * 
 * @param t Pointer to the hash table.
 * @param key IATA code of the airport to search for.
 * @return A string with the airport's attributes (code, name, city, country, type), or `NULL` if not found.
 */
char *searchHashTableAirports(GHashTable *t, const char *key);

/**
 * @brief Destroys the hash table and frees all associated memory.
 * 
 * @param t Pointer to the hash table to be destroyed.
 */
void destroyHashTableAirports(GHashTable *t);

#endif