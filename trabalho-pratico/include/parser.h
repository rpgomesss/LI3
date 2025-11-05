#ifndef PARSER_H
#define PARSER_H

#include <glib.h>
#include "gestores/gestorVoos.h"

void lerCSV_Flights(FlightTable *t, char* ficheiro);

void parser(char *dataset_path, FlightTable* f, GHashTable* arprt, GHashTable* arnvs) ;

#endif

