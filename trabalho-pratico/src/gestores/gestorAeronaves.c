#include "../../include/entidades/aeronaves.h"

#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>

GHashTable *createHashTable(){
    GHashTable *aeronaves = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,              
        destroyAeronave    
    );

    return aeronaves;
}

void insertHashTable(GHashTable *t, char *identifier, char *manufacturer, char *model, int year, int capacity, int range){
    Aeronave* a = createAeronave();
    setIdentifier(a, identifier);
    setManufacturer(a, manufacturer);
    setModel(a, model);
    setYear(a, year);
    setCapacity(a, capacity);
    setRange(a, range);
    g_hash_table_insert(t, identifier, a);
}

gpointer procuraHashTableAeronaves(GHashTable *t, char *key){
    return g_hash_table_lookup(t, key);
}

void destroyHashTableAeronaves(GHashTable *t){
    g_hash_table_destroy(t);
}