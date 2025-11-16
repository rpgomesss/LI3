#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>

GHashTable *createHashTablePassengers(){
    GHashTable *passengers = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,              
        free    
    );

    return passengers;
}

void destroyHashTablePassengers(GHashTable *t) {
    g_hash_table_destroy(t);
}

void addPassengers(GHashTable *t, const char *documentNumber) {
    g_hash_table_insert(t, strdup(documentNumber), NULL);
}

int existsPassengers(GHashTable *t, const char *documentNumber) {
    if(g_hash_table_contains(t, documentNumber)){
        return 1;
    }
    return 0;
}