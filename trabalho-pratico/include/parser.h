#ifndef PARSER_H
#define PARSER_H

#include <glib.h>
#include "managers/flightsManager.h"

void lerCSVFlights(FlightTable *t, char* ficheiro, GHashTable *arnvs);

void lerCSVAircrafts(GHashTable *t, const char *ficheiro);

void lerCSVAirports(GHashTable *t, const char *ficheiro);

void lerCSVPassengers(const char *ficheiro, GHashTable *passageiros);

void lerCSVReservations(const char *ficheiro, GHashTable *passageiros, FlightTable *voos);

char *removeDoubleQuotes(char *s);

char *nextSafeField(char **contexto);

char *nextField(char **saveptr);

int verifyDocumentNumber(const char *documentNumber);

int verifyFlightId(const char *id);

void parser(char *dataset_path, FlightTable* f, GHashTable* arprt, GHashTable* arnvs, GHashTable *passageiros);

void addErrorsFile(char* name, char* line);

void closeAllErrorFiles();

int verifyFlights(char *id, char *departure, char *actualDeparture,
                 char *arrival, char *actualArrival, char *origin,
                 char *destination, char *status, char *aircraft, GHashTable *arnvs) ;

#endif