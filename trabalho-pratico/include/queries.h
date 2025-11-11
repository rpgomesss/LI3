#ifndef QUERIES_H
#define QUERIES_H
#include <glib.h>

#include "gestores/gestorVoos.h"

void processOutput(char *output, int lineNum, int deveLiberar);

char* query1 (char* code, GHashTable* arprt) ;

char* query2 (char* n, char* manufacturer, FlightTable* f, GHashTable* arnvs);

char* query3 (char* initial_date, char* final_date, FlightTable* f, GHashTable* arprt);

void queries(char *file, FlightTable* f, GHashTable* arprt, GHashTable* arnvs) ;

#endif 