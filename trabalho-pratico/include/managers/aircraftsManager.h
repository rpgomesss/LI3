#ifndef AIRCRAFTSMANAGER_H
#define AIRCRAFTSMANAGER_H

#include "entities/aircrafts.h"
#include <glib.h>

/**
 * @brief Creates a new hash table for storing Aircraft objects.
 *
 * The table uses strings as keys (aircraft identifiers) and Aircraft* as values.
 * Keys are automatically freed using g_free(), and values are freed using destroyAircraft().
 *
 * @return A newly created GHashTable*.
 */
GHashTable *createHashTableAircrafts();

/**
 * @brief Inserts a new aircraft into the hash table.
 *
 * Internally creates an Aircraft structure, populates all fields, and inserts it into the hash table indexed by a duplicated copy of the identifier.
 *
 * @param t Hash table where the aircraft will be inserted.
 * @param identifier Aircraft identifier.
 * @param manufacturer Manufacturer name.
 * @param model Model name.
 * @param year Year of manufacture.
 * @param capacity Passenger capacity.
 * @param range Aircraft range.
 */
void insertHashTableAircrafts(GHashTable *t, char* identifier, char *manufacturer,
                              char *model, int year, int capacity, int range);

/**
 * @brief Searches for an aircraft in the hash table.
 *
 * @param t Hash table to search.
 * @param key Aircraft identifier.
 * @return Pointer to the stored Aircraft or NULL if not found.
 */
gpointer searchHashTableAircrafts(GHashTable *t, char* key);

/**
 * @brief Generates a string representing an aircraft.
 *
 * The returned string contains: "identifier,manufacturer,model".
 * The caller is responsible for freeing the returned string.
 *
 * @param t Hash table containing the aircraft.
 * @param code Identifier of the aircraft.
 * @return Newly allocated string or NULL if the aircraft does not exist.
 */
char* getAircraftString(GHashTable *t, char *code);

/**
 * @brief Checks if an aircraft exists in the hash table.
 *
 * @param t Hash table to search.
 * @param key Identifier of the aircraft.
 * @return 1 if found, 0 otherwise.
 */
int existsAircraft(GHashTable *t, const char *key);

/**
 * @brief Get the manufacturer of an aircraft from the hash table.
 *
 * The returned string is duplicated using getManufacturer() and must be freed by the caller.
 *
 * @param t Hash table to search.
 * @param key Identifier of the aircraft.
 * @return Newly allocated string with the manufacturer or NULL if not found.
 */
char* getManufacturerFromHash(GHashTable *t, char *key);

/**
 * @brief Destroys the aircraft hash table and frees all elements.
 *
 * Uses GLib's g_hash_table_destroy(), which will also call the provided destroy functions for keys and values.
 *
 * @param t Hash table to destroy.
 */
void destroyHashTableAircrafts(GHashTable *t);

#endif
