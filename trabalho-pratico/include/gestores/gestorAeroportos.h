#ifndef GESTORAEROPORTOS_H
#define GESTORAEROPORTOS_H

#include "../entidades/aeroportos.h"
#include <glib.h>

GHashTable *createHashTable_Aeroporto();

void insertHashTable_Aeroporto(GHashTable *t, char *code, char *name, char *city, 
char *country, double latitude, double longitude, char *icao, char *type);

char **procuraHashTable_Aeroporto(GHashTable *t, const char *key);

void freeAtributosAeroporto(char **atributos);

void destroyHashTable_Aeroporto(GHashTable *t);






#endif