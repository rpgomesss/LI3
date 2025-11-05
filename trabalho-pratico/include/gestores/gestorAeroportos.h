#ifndef GESTORAEROPORTOS_H
#define GESTORAEROPORTOS_H

#include "../entidades/aeroportos.h"
#include <glib.h>

GHashTable *createHashTable_Aeroporto();

void insertHashTable_Aeroporto(GHashTable *t, char *code, char *name, char *city, 
char *country, double latitude, double longitude, char *icao, char *type);

gpointer procuraHashTable(GHashTable *t, char *key);

void destroyHashTable(GHashTable *t);

#endif