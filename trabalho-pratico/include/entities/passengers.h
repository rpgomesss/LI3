#ifndef PASSENGERS_H
#define PASSENGERS_H

#include <string.h>
#include <glib.h>

typedef struct passenger Passenger;

/**
 * @brief Creates and initializes a new passenger.
 *
 * All fields are initialized to NULL.
 * The user is responsible for freeing the passenger using freePassenger().
 *
 * @return Pointer to a new Passenger instance.
 */
Passenger *createPassenger();

/**
 * @brief Gets a copy of the passenger document number.
 *
 * @param p Constant pointer to the passenger.
 * @return A duplicated string containing the document number. Must be freed by the caller.
 */
char *getPassengerDocumentNumber(const Passenger *p);

/**
 * @brief Gets a copy of the passenger first name.
 *
 * @param p Constant pointer to the passenger.
 * @return A duplicated string containing the first name. Must be freed by the caller.
 */
char *getPassengerFirstName(const Passenger *p);

/**
 * @brief Gets a copy of the passenger last name.
 *
 * @param p Constant pointer to the passenger.
 * @return A duplicated string containing the last name. Must be freed by the caller.
 */
char *getPassengerLastName(const Passenger *p);

/**
 * @brief Gets a copy of the passenger date of birth.
 *
 * @param p Constant pointer to the passenger.
 * @return A duplicated string containing the date of birth. Must be freed by the caller.
 */
char *getPassengerDob(const Passenger *p);

/**
 * @brief Gets a copy of the passenger nationality.
 *
 * @param p Constant pointer to the passenger.
 * @return A duplicated string containing the nationality. Must be freed by the caller.
 */
char *getPassengerNationality(const Passenger *p);

/**
 * @brief Gets a copy of the passenger gender.
 *
 * @param p Constant pointer to the passenger.
 * @return A duplicated string containing the gender. Must be freed by the caller.
 */
char *getPassengerGender(const Passenger *p);

/**
 * @brief Sets the passenger document number.
 *
 * @param p Pointer to the passenger.
 * @param doc A string containing the document number.
 */
void setPassengerDocumentNumber(Passenger *p, char *doc);

/**
 * @brief Sets the passenger first name.
 *
 * @param p Pointer to the passenger.
 * @param fn A string containing the first name.
 */
void setPassengerFirstName(Passenger *p, const char *fn);

/**
 * @brief Sets the passenger last name.
 *
 * @param p Pointer to the passenger.
 * @param ln A string containing the last name.
 */
void setPassengerLastName(Passenger *p, const char *ln);

/**
 * @brief Sets the passenger date of birth.
 *
 * @param p Pointer to the passenger.
 * @param dob A string containing the date of birth.
 */
void setPassengerDob(Passenger *p, const char *dob);

/**
 * @brief Sets the passenger nationality.
 *
 * @param p Pointer to the passenger.
 * @param nat A string containing the nationality.
 */
void setPassengerNationality(Passenger *p, const char *nat);

/**
 * @brief Sets the passenger gender.
 *
 * @param p Pointer to the passenger.
 * @param g A string containing the gender.
 */
void setPassengerGender(Passenger *p, const char *g);

/**
 * @brief Frees all memory associated with a passenger.
 *
 * @param p Pointer to the passenger to free.
 */
void freePassenger(Passenger *p);

#endif