#ifndef CATALOG_H
#define CATALOG_H

#include "managers/flightsManager.h"
#include "managers/airportsManager.h"
#include "managers/aircraftsManager.h"
#include "managers/passengersManager.h"
#include "managers/reservationsManager.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct catalog Catalog;

/**
 * @brief Creates a new catalog containing all data managers.
 * 
 * @return Pointer to the newly created catalog.
 */
Catalog* createCatalog();

/**
 * @brief Finalizes all data structures in the catalog (sorts, optimizes memory).
 * Call this after loading the dataset and before executing queries.
 * 
 * @param cat Pointer to the catalog.
 */
void finalizeCatalog(Catalog *cat);

/**
 * @brief Destroys the catalog and all its managers. ?
 * 
 * @param cat Pointer to the catalog.
 */
void destroyCatalog(Catalog *cat);

/**
 * @brief Gets a specific manager from the catalog (internal use).
 * These functions are used internally by queries.
 */
FlightsManager* getFlightsManager(Catalog *cat);
AirportsManager* getAirportsManager(Catalog *cat);
AircraftsManager* getAircraftsManager(Catalog *cat);
PassengersManager* getPassengersManager(Catalog *cat);
ReservationsManager* getReservationsManager(Catalog *cat);

#endif
