#ifndef PARSER_H
#define PARSER_H

#include <glib.h>
#include "managers/flightsManager.h"
#include "managers/airportsManager.h"  


/**
 * @brief Reads flights from a CSV file and populates the FlightTable.
 *
 * @param t Pointer to FlightTable.
 * @param file Path to flights CSV file.
 * @param aircrafts Hash table containing aircrafts (used for validation).
 */
void lerCSVFlights(FlightsManager *t, char* ficheiro, AircraftsManager *arnvs);

/**
 * @brief Reads aircrafts from a CSV file and populates a hash table.
 *
 * @param t Hash table to populate.
 * @param file Path to aircrafts CSV file.
 */
void lerCSVAircrafts(GHashTable *t, const char *file);

/**
 * @brief Reads airports from a CSV file and populates a hash table.
 *
 * @param t AirportsManager to populate.
 * @param file Path to airports CSV file.
 */
void lerCSVAirports(AirportsManager *t, const char *file);

/**
 * @brief Reads passengers from a CSV file and populates a hash table.
 *
 * @param file Path to passengers CSV file.
 * @param passengers Hash table to populate.
 */
void lerCSVPassengers(const char *file, GHashTable *passengers);

/**
* @brief Reads reservations CSV file and parses all entries.
*
* @param file Path to reservations CSV file.
* @param passengers Hash table of passengers.
* @param flights FlightTable pointer.
*/
void lerCSVReservations(const char *ficheiro, GHashTable *passageiros, FlightTable *voos);

/**
 * @brief Removes double quotes from a string.
 *
 * @param s Input string.
 * @return Modified string without quotes.
 */
char *removeDoubleQuotes(char *s);

/**
 * @brief Gets the next CSV field, handling quoted fields with commas.
 *
 * If a field starts with a quote but does not end with one, it concatenates subsequent fields until the closing quote is found.
 *
 * @param state Pointer to the strtok_r context.
 * @return Heap-allocated string of the next field, without quotes, or NULL.
 */
char *nextSafeField(char **state);

/**
 * @brief Returns the next CSV field (simple version).
 *
 * @param state Context pointer.
 * @return Pointer to next field.
 */
char *nextField(char **state);

/**
 * @brief Verifies the format of a passenger document number.
 *
 * @param documentNumber Document number to verify.
 * @return 1 if valid, 0 otherwise.
 */
int verifyDocumentNumber(const char *documentNumber);

/**
 * @brief Verifies the format of a flight ID.
 *
 * @param id Flight ID to verify.
 * @return 1 if valid, 0 otherwise.
 */
int verifyFlightId(const char *id);

/**
 * @brief Parses the dataset directory and loads all CSV files.
 *
 * @param dataset_path Path to dataset directory.
 * @param flights FlightTable pointer.
 * @param airports AirportsManager pointer.
 * @param aircrafts Hash table for aircrafts.
 * @param passengers Hash table for passengers.
 */
void parser(char *dataset_path, FlightTable* flights, AirportsManager* airports, GHashTable* aircrafts, GHashTable *passengers);

/**
 * @brief Adds a line to the corresponding error file.
 *
 * @param name Name of the error file.
 * @param line Line to append.
 */
void addErrorsFile(char* name, char* line);

/**
 * @brief Closes all opened error files.
 */
void closeAllErrorFiles();

/**
 * @brief Verifies the correctness of flight fields.
 *
 * @param id Flight ID.
 * @param departure Scheduled departure.
 * @param actualDeparture Actual departure.
 * @param arrival Scheduled arrival.
 * @param actualArrival Actual arrival.
 * @param origin Origin airport code.
 * @param destination Destination airport code.
 * @param status Flight status.
 * @param aircraft Aircraft identifier.
 * @param aircrafts Hash table of aircrafts for validation.
 * @return 1 if all fields are valid, 0 otherwise.
 */
int verifyFlights(char *id, char *departure, char *actualDeparture,
                 char *arrival, char *actualArrival, char *origin,
                 char *destination, char *status, char *aircraft, AircraftsManager* aircrafts)

#endif
