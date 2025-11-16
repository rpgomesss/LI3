#include "managers/aircraftsManager.h"

#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>

GHashTable *createHashTableAircrafts(){
    GHashTable *aircrafts = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,              
        destroyAircraft    
    );

    return aircrafts;
}

void insertHashTableAircrafts(GHashTable *t, char *identifier, char *manufacturer, char *model, int year, int capacity, int range){
    Aircraft* a = createAircraft();
    setIdentifier(a, identifier);
    setManufacturer(a, manufacturer);
    setModel(a, model);
    setYear(a, year);
    setCapacity(a, capacity);
    setRange(a, range);
    g_hash_table_insert(t, strdup(identifier), a);
}

char* getAircraftString(GHashTable *t, char *code) {
    if (!t || !code) return NULL;

    Aircraft *a = g_hash_table_lookup(t, code);
    if (!a) return NULL; 

    char *identifier = getIdentifier(a);
    char *manufacturer = getManufacturer(a);
    char *model = getModel(a); 

    if (!identifier || !manufacturer || !model)
        return NULL;

    size_t len = strlen(identifier) + strlen(manufacturer) + strlen(model) + 3;
    char *result = malloc(len);
    if (!result) return NULL;

    snprintf(result, len, "%s,%s,%s", identifier, manufacturer, model);
    free(identifier);
    free(manufacturer);
    free(model);
    return result; 
}

gpointer searchHashTableAircrafts(GHashTable *t, char *key){
    return g_hash_table_lookup(t, key);
}

int existsAircraft(GHashTable *t, const char *key) {
    return g_hash_table_contains(t, key);
}

char* getManufacturerFromHash(GHashTable *t, char *key) {
    gpointer aircraft = searchHashTableAircrafts(t, key);
    if (!aircraft) return NULL;
    return getManufacturer(aircraft);
}

void destroyHashTableAircrafts(GHashTable *t){
    g_hash_table_destroy(t);
}