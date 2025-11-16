#ifndef AIRCRAFTS_H
#define AIRCRAFTS_H

#include <glib.h>

typedef struct aircraft Aircraft;

/**
 * @brief Creates and initializes a new aircraft.
 *
 * All fields are initialized to NULL or 0.
 * The user is responsible for freeing the aircraft using destroyAircraft().
 *
 * @return Pointer to a new Aircraft instance.
 */
Aircraft *createAircraft();

/**
 * @brief Gets a copy of the aircraft identifier.
 *
 * @param a Constant pointer to the aircraft.
 * @return A duplicated string containing the identifier. Must be freed by the caller.
 */
char *getIdentifier(const Aircraft *a);

/**
 * @brief Sets the identifier of the aircraft.
 *
 * The string is internally duplicated with strdup.
 *
 * @param a Pointer to the aircraft.
 * @param i A string containing the new identifier of an aircraft.
 */
void setIdentifier(Aircraft *a, const char *i);

/**
 * @brief Gets a copy of the aircraft manufacturer.
 *
 * @param a Constant pointer to the aircraft.
 * @return A duplicated string containing the manufacturer. Must be freed by the caller.
 */
char *getManufacturer(const Aircraft *a);

/**
 * @brief Sets the manufacturer of the aircraft.
 *
 * @param a Pointer to the aircraft.
 * @param m A string containing the new manufacturer of an aircraft.
 */
void setManufacturer(Aircraft *a, const char *m);

/**
 * @brief Gets a copy of the aircraft model.
 *
 * @param a Constant pointer to the aircraft.
 * @return A duplicated string containing the model. Must be freed by the caller.
 */
char *getModel(const Aircraft *a);

/**
 * @brief Sets the model of the aircraft.
 *
 * @param a Pointer to the aircraft.
 * @param m A string containing the new model of an aircraft.
 */
void setModel(Aircraft *a, const char *m);

/**
 * @brief Gets the year of manufacture of the aircraft.
 *
 * @param a Constant pointer to the aircraft.
 * @return Year of manufacture.
 */
int getYear(const Aircraft *a);

/**
 * @brief Sets the year of manufacture of the aircraft.
 *
 * @param a Pointer to the aircraft.
 * @param y A int representing the year of manufacture of an aircraft.
 */
void setYear(Aircraft *a, const int y);

/**
 * @brief Gets the passenger capacity of the aircraft.
 *
 * @param a Constant pointer to the aircraft.
 * @return Capacity.
 */
int getCapacity(const Aircraft *a);

/**
 * @brief Sets the passenger capacity of the aircraft.
 *
 * @param a Pointer to the aircraft.
 * @param c A int representing the capacity of an aircraft.
 */
void setCapacity(Aircraft *a, const int c);

/**
 * @brief Gets the range of the aircraft.
 *
 * @param a Constant pointer to the aircraft.
 * @return Range.
 */
int getRange(const Aircraft *a);

/**
 * @brief Sets the range of the aircraft.
 *
 * @param a Pointer to the aircraft.
 * @param r A int representing the range of an aircraft.
 */
void setRange(Aircraft *a, const int r);

/**
 * @brief Frees all memory associated with an aircraft.
 *
 * This function is GLib‑compatible and can be used as a destroy notifier in GHashTable.
 *
 * @param aircraft Generic pointer to the object to destroy.
 */
void destroyAircraft(gpointer aircraft);

#endif
