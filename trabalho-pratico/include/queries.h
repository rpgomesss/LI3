#ifndef QUERIES_H
#define QUERIES_H
#include <glib.h>

char* query1 (GHashTable *t, char* code);

char* query2 (char* n, char* manufacturer);

char* query3 (char* initial_date, char* final_date);

void queries(char* file);

#endif 