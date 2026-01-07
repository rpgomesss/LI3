#ifndef AIRCRAFTSMANAGER_H
#define AIRCRAFTSMANAGER_H

#include "entities/aircrafts.h"
#include <glib.h>

typedef struct aircraftsmanager AircraftsManager;

AircraftsManager *createAircraftsManager();

void freeAircraftsManager(AircraftsManager *am);

char* getAircraftManagerManufacturer(AircraftsManager* m, char *id);

char* getAircraftManagerModel(AircraftsManager* m, char *id);

void incrementAircraftFlight(AircraftsManager *am, char *aircraftId, char *manufacturer, char *model);

void sortAircraftCounts(AircraftsManager *am);

int getAircraftCountSize(AircraftsManager *am);

//AircraftCount *getAircraftCountAt(AircraftsManager *am, int index);

void getAircraftCounts(AircraftsManager *am, char ***aircraftIds, char ***manufacturers, char ***models, int **counts, int *n);

void addAircraft(AircraftsManager *a, char *identifier, char *manufacturer, char *model, int year);

int existsAircraft(AircraftsManager *a, char *identifier);

#endif