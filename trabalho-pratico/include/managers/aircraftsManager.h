#ifndef AIRCRAFTSMANAGER_H
#define AIRCRAFTSMANAGER_H

#include "entities/aircrafts.h"

typedef struct aircraftsmanager AircraftsManager;

/**
 * @brief Creates and initializes a new AircraftsManager.
 *
 * @return Pointer to a new AircraftsManager instance.
 */
AircraftsManager *createAircraftsManager();

/**
 * @brief Frees all memory associated with an AircraftsManager.
 *
 * @param am Pointer to the AircraftsManager to destroy.
 */
void freeAircraftsManager(AircraftsManager *am);

/**
 * @brief Gets the manufacturer of a given aircraft by its id.
 *
 * @param m Pointer to the AircraftsManager.
 * @param id Aircraft identifier.
 * @return A duplicated string containing the manufacturer. Must be freed by the caller.
 */
char *getAircraftManagerManufacturer(AircraftsManager *m, char *id);

/**
 * @brief Gets the model of a given aircraft by its id.
 *
 * @param m Pointer to the AircraftsManager.
 * @param id Aircraft identifier.
 * @return A duplicated string containing the model. Must be freed by the caller.
 */
char *getAircraftManagerModel(AircraftsManager *m, char *id);

/**
 * @brief Increments the flight count of an aircraft.
 *
 * If the aircraft is already registered, its flight count is incremented.
 * Otherwise, the aircraft is added and initialized.
 *
 * @param am Pointer to the AircraftsManager.
 * @param aircraftId Aircraft identifier.
 * @param manufacturer Aircraft manufacturer.
 * @param model Aircraft model.
 */
void incrementAircraftFlight(AircraftsManager *am,
                             char *aircraftId,
                             char *manufacturer,
                             char *model);

/**
 * @brief Sorts aircrafts by their flight counts.
 *
 * @param am Pointer to the AircraftsManager.
 */
void sortAircraftCounts(AircraftsManager *am);

/**
 * @brief Gets the number of aircrafts with recorded flight counts.
 *
 * @param am Pointer to the AircraftsManager.
 * @return Number of aircrafts in the statistics structure.
 */
int getAircraftCountSize(AircraftsManager *am);

/**
 * @brief Retrieves aircraft flight statistics.
 *
 * @param am Pointer to the AircraftsManager.
 * @param aircraftIds Output array of aircraft identifiers.
 * @param manufacturers Output array of manufacturers.
 * @param models Output array of models.
 * @param counts Output array of flight counts.
 * @param n Output number of aircrafts.
 */
void getAircraftCounts(AircraftsManager *am,
                       char ***aircraftIds,
                       char ***manufacturers,
                       char ***models,
                       int **counts,
                       int *n);

/**
 * @brief Adds a new aircraft to the manager.
 *
 * @param a Pointer to the AircraftsManager.
 * @param identifier Aircraft identifier.
 * @param manufacturer Aircraft manufacturer.
 * @param model Aircraft model.
 * @param year Year of manufacture.
 */
void addAircraft(AircraftsManager *a,
                 char *identifier,
                 char *manufacturer,
                 char *model,
                 int year);

/**
 * @brief Checks if an aircraft exists in the manager.
 *
 * @param a Pointer to the AircraftsManager.
 * @param identifier Aircraft identifier.
 * @return 1 if the aircraft exists, 0 otherwise.
 */
int existsAircraft(AircraftsManager *a, char *identifier);

#endif