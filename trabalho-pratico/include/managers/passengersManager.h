#ifndef PASSENGERSMANAGER_H
#define PASSENGERSMANAGER_H 

#include <glib.h>

GHashTable *createHashTablePassengers();

void destroyHashTablePassengers(GHashTable *t);

void addPassengers(GHashTable *t, const char *documentNumber);

int existsPassengers(GHashTable *t, const char *documentNumber);

#endif