#include "../../include/gestores/gestorAeroportos.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>

GHashTable *createHashTable_Aeroporto(){
    GHashTable *aeroportos = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        NULL,              
        destroyAeroporto    
    );

    return aeroportos;
}

void insertHashTable_Aeroporto(GHashTable *t, char *code, char *name, char *city, 
    char *country, double latitude, double longitude, char *icao, char *type)
{
    Aeroporto* a = createAeroporto();
    setCode(a,code);
    setName(a,name);
    setCity(a,city);
    setCountry(a,country);
    setLatitude(a,latitude);
    setLongitude(a,longitude);
    setIcao(a,icao);
    setType(a,type);
    g_hash_table_insert(t,code,a);
}

char **procuraHashTable_Aeroporto(GHashTable *t, const char *key) {
    Aeroporto *a = g_hash_table_lookup(t, key);
    if (!a) return NULL; // não encontrado

    char **atributos = malloc(9 * sizeof(char *));
    if (!atributos) return NULL;

    char buffer[64];

    atributos[0] = getCode(a);
    atributos[1] = getName(a);
    atributos[2] = getCity(a);
    atributos[3] = getCountry(a);

    snprintf(buffer, sizeof(buffer), "%.8f", getLatitude(a));
    atributos[4] = buffer;

    snprintf(buffer, sizeof(buffer), "%.8f", getLongitude(a));
    atributos[5] = buffer;

    atributos[6] = getIcao(a);
    atributos[7] = getType(a);
    atributos[8] = NULL;

    return atributos;
}

void freeAtributosAeroporto(char **atributos) {
    for (int i = 0; atributos[i] != NULL; i++) {
        free(atributos[i]);
    }
    free(atributos);
}


void destroyHashTable_Aeroporto(GHashTable *t) {
    g_hash_table_destroy(t);
}

