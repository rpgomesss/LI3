#ifndef AIRCRAFTS_H
#define AIRCRAFTS_H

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
 * @brief Frees all memory associated with an aircraft.
 *
 * @param aircraft A pointer to the aircraft to destroy.
 */
void destroyAircraft(Aircraft *a);

#endif