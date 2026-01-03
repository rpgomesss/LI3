#ifndef QUERIES_H
#define QUERIES_H

#include <glib.h>
#include "managers/flightsManager.h"
#include "managers/passengersManager.h"
#include "managers/airportsManager.h"
#include "managers/aircraftsManager.h"

typedef struct queryresult1 QueryResult1;
typedef struct queryresult2 QueryResult2;
typedef struct queryresult3 QueryResult3;
typedef struct queryresult4 QueryResult4;
typedef struct queryresult5line QueryResult5Line;
typedef struct queryresult5 QueryResult5;
typedef struct queryresult6 QueryResult6;

void formatQuery1(QueryResult1* q1, char* output, int size, char separator);

void processOutput(char *output, int lineNum);

QueryResult1* query1(char *code, AirportsManager *t);

QueryResult2 **query2(AircraftsManager *am, int N, char *manufacturerFilter);

QueryResult3* query3(AirportsManager* airports, FlightsManager* flights, char* begin_date, char* end_date);

QueryResult4* query4(PassengersManager* passengers, char* begin_date, char* end_date);

QueryResult5* query5(AirlineStatsManager *m, int N);

QueryResult6 *query6(PassengersManager *p, char *nationality);

//void queries(char *file, FlightTable* f, AirportsManager* airports, GHashTable* aircrafts);


#endif
