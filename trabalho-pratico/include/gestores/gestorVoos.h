#ifndef GESTORVOOS_H
#define GESTORVOOS_G

#include <stdlib.h>
#include "entidades/voos.h"

typedef struct datetime Datetime;
typedef enum status Status;
typedef struct flightTable FlightTable;

FlightTable* createFlightTable();

void destroyFlightTable(FlightTable *t);

char** findFlightsBetween(FlightTable *t, Datetime start, Datetime end, size_t *outCount);

void* newFlight(FlightTable* t, char* id, Datetime departure, Datetime arrival,
                  const char* origin, const char* destination,
                  const char* aircraft, const char* airline,
                  const char* tracking_url, Status status, int gate);

#endif