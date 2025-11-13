#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>

GHashTable *createHashTablePassageiros(){
    GHashTable *passageiros = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,              
        free    
    );

    return passageiros;
}

void destroyHashTable_Passageiros(GHashTable *t) {
    g_hash_table_destroy(t);
}

void adicionaPassageiro(GHashTable *t, const char *documentNumber) {
    g_hash_table_insert(t, strdup(documentNumber), NULL);
}

int existePassageiro(GHashTable *t, const char *documentNumber) {
    if(g_hash_table_contains(t, documentNumber)){ 
        return 1;
    }
    return 0;
}