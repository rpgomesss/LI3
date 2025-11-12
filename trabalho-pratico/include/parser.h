#ifndef PARSER_H
#define PARSER_H

#include <glib.h>
#include "gestores/gestorVoos.h"

void lerCSV_Flights(FlightTable *t, char* ficheiro);

void lerCSV_Aeronaves(GHashTable *t, const char *ficheiro);

void lerCSV_Aeroportos(GHashTable *t, const char *ficheiro);

void lerCSV_Passageiros(const char *ficheiro);

char *tiraAspas(char *s);

char *proximoCampoSeguro(char **contexto);

char *proximoCampo(char **saveptr);

int verificaDocumentNumber(const char *documentNumber);

void parser(char *dataset_path, FlightTable* f, GHashTable* arprt, GHashTable* arnvs) ;

#endif

