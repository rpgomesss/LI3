#include "../../include/gestores/gestorAeronaves.h"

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

GHashTable *insertHashTable(GHashTable *t, Aeronave *a){
    g_hash_table_insert(t, GINT_TO_POINTER(getIdentifier(a)), a);
}

Aeronave *procuraHashTable(GHashTable *t, int key){
    g_hash_table_lookup(t, key);
}

void destroyHashTable(GHashTable *t){
    g_hash_table_destroy(t);
}