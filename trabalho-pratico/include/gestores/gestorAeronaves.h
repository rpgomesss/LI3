#ifndef GESTOR_AERONAVES_H
#define GESTOR_AERONAVES_H 

#include "../entidades/aeronaves.h"
#include <glib.h>

GHashTable *createHashTable();

void insertHashTable(GHashTable *t, char* identifier, char *manufacturer, 
                        char *model, int year, int capacity, int range);

gpointer procuraHashTableAeronaves(GHashTable *t, char* key);

char* getAircraftString(GHashTable *t, char *code);

int existeAeronave(GHashTable *t, const char *key);

char* getManufacturerFromHash(GHashTable *arnvs, char *code);

void destroyHashTableAeronaves(GHashTable *t);

#endif