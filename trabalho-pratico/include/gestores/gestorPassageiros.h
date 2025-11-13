#ifndef GESTOR_PASSAGEIROS_H
#define GESTOR_PASSAGEIROS_H 

#include <glib.h>

GHashTable *createHashTablePassageiros();

void destroyHashTable_Passageiros(GHashTable *t);

void adicionaPassageiro(GHashTable *t, const char *documentNumber);

int existePassageiro(GHashTable *t, const char *documentNumber);

#endif