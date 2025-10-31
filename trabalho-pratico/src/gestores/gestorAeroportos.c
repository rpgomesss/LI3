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

gpointer procuraHashTable(GHashTable *t, char *key){
    return g_hash_table_lookup(t,key);
}

void destroyHashTable(GHashTable *t) {
    g_hash_table_destroy(t);
}

