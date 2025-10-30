#include "../../include/entidades/aeronaves.h"

#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>

GHashTable *createHashTable(){
    GHashTable *aeronaves = g_hash_table_new_full(
        g_direct_hash,
        g_direct_equal,
        NULL,              
        destroyAeronave    
    );

    return aeronaves;
}

void insertHashTable(GHashTable *t, int identifier, char *manufacturer, char *model, int year, int capacity, int range){
    Aeronave* a = createAeronave();
    setIdentifier(a, identifier);
    setManufacturer(a, manufacturer);
    setModel(a, model);
    setYear(a, year);
    setCapacity(a, capacity);
    setRange(a, range);
    g_hash_table_insert(t, GINT_TO_POINTER(identifier), a);
}

gpointer procuraHashTable(GHashTable *t, int key){
    return g_hash_table_lookup(t, GINT_TO_POINTER(key));
}

void destroyHashTable(GHashTable *t){
    g_hash_table_destroy(t);
}