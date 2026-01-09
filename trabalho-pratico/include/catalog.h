#ifndef CATALOG_H
#define CATALOG_H

#include <stdio.h>
#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "managers/aircraftsManager.h"
#include "managers/passengersManager.h"
#include "managers/reservationsManager.h"



typedef struct catalog Catalog;

/**
 * @brief Creates a new catalog containing all data managers.
 * 
 * @return Pointer to the newly created catalog.
 */
Catalog* createCatalog();

/**
 * @brief Finalizes all data structures in the catalog.
 * Call this after loading the dataset and before executing queries.
 * 
 * @param cat Pointer to the catalog.
 */
void finalizeCatalog(Catalog *cat);

/**
 * @brief Destroys the catalog.
 * 
 * @param cat Pointer to the catalog.
 */
void destroyCatalog(Catalog *cat);

/**
 * @brief Provides access to the FlightsManager.
 * @param cat Pointer to a Catalog object.
 * @return Pointer to a FlightsManager.
 */
FlightsManager* getFlightsManager(Catalog *cat);

/**
 * @brief Provides access to the AirportsManager.
 * @param cat Pointer to a Catalog object.
 * @return Pointer to an AirportsManager.
 */
AirportsManager* getAirportsManager(Catalog *cat);

/**
 * @brief Provides access to the AircraftsManager.
 * @param cat Pointer to a Catalog object.
 * @return Pointer to an AircraftsManager.
 */
AircraftsManager* getAircraftsManager(Catalog *cat);

/**
 * @brief Provides access to the PassengersManager.
 * @param cat Pointer to a Catalog object.
 * @return Pointer to a PassengersManager.
 */
PassengersManager* getPassengersManager(Catalog *cat);


#endif
