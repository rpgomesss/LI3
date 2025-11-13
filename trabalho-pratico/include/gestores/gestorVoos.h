#ifndef GESTORVOOS_H
#define GESTORVOOS_G

#include <stdlib.h>
#include "entidades/voos.h"

typedef struct datetime Datetime;
typedef enum status Status;
typedef struct AircraftCount AircraftCount;
typedef struct flightTable FlightTable;

FlightTable* createFlightTable();

void destroyFlightTable(FlightTable *t);

char** findFlightsBetween(FlightTable *t, Datetime start, Datetime end, size_t *outCount);

void newFlight(FlightTable* t, char* id, Datetime departure, Datetime arrival,
                  char* origin, char* destination,
                  char* aircraft, char* airline,
                  char* tracking_url, Status status, int gate);

void addAircrafts(FlightTable *t, char **codes, int *counts, int n);

AircraftCount* getAircrafts(FlightTable *t, size_t *outCount);

AircraftCount* getFirstAircrafts(FlightTable *t, int n, size_t *outCount);

int existeVoo(FlightTable *t, char *flight_id);

int voosConectados(FlightTable *t, char *id1, char *id2) ;

#endif