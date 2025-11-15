#ifndef PARSER_H
#define PARSER_H

#include <glib.h>
#include "gestores/gestorVoos.h"

void lerCSV_Flights(FlightTable *t, char* ficheiro, GHashTable *arnvs);

void lerCSV_Aeronaves(GHashTable *t, const char *ficheiro);

void lerCSV_Aeroportos(GHashTable *t, const char *ficheiro);

void lerCSV_Passageiros(const char *ficheiro, GHashTable *passageiros);

void lerCSV_Reservations(const char *ficheiro, GHashTable *passageiros, FlightTable *voos);

char *tiraAspas(char *s);

char *proximoCampoSeguro(char **contexto);

char *proximoCampo(char **saveptr);

int verificaDocumentNumber(const char *documentNumber);

int verificaFlightId(const char *id);

void parser(char *dataset_path, FlightTable* f, GHashTable* arprt, GHashTable* arnvs, GHashTable *passageiros);

void addErrorsFile(char* name, char* line);

void closeAllErrorFiles();

int verificaVoos(char *id, char *departure, char *actualDeparture,
                 char *arrival, char *actualArrival, char *origin,
                 char *destination, char *status, char *aircraft, GHashTable *arnvs) ;

#endif