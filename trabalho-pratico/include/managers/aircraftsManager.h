#ifndef AIRCRAFTSMANAGER_H
#define AIRCRAFTSMANAGER_H

#include "entities/aircrafts.h"
#include <glib.h>

typedef struct aircraftManager AircraftManager;

AircraftManager *createAircraftManager();

void freeAircraftManager(AircraftManager *am);

void incrementAircraftFlight(AircraftManager *am, char *aircraftId, char *manufacturer, char *model);

void sortAircraftCounts(AircraftManager *am);

int getAircraftCountSize(AircraftManager *am);

AircraftCount *getAircraftCountAt(AircraftManager *am, int index);

void getAircraftCounts(AircraftManager *am, char ***aircraftIds, char ***manufacturers, char ***models, int **counts, int *n);

#endif