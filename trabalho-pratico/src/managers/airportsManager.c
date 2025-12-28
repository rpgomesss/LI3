#include "managers/airportsManager.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>


struct airportsManager {
    GHashTable *table;
};

AirportsManager* createAirportsManager(){
    AirportsManager *manager = malloc(sizeof(AirportsManager));
    manager->table = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        free,              
        (GDestroyNotify)destroyAirport    
    );
    return manager;
}

void insertAirport(AirportsManager *t, char *code, char *name, char *city, 
    char *country, double latitude, double longitude, char *icao, char *type)
{
    Airport* a = createAirport();
    setCode(a,code);
    setName(a,name);
    setCity(a,city);
    setCountry(a,country);
    setLatitude(a,latitude);
    setLongitude(a,longitude);
    setIcao(a,icao);
    setType(a,type);
    g_hash_table_insert(t->table, strdup(code), a);
}

char* searchAirport(AirportsManager *t, const char *key) {
    Airport *a = g_hash_table_lookup(t->table, key);
    if (!a) return NULL; 

    char *code = getCode(a);
    char *name = getName(a);
    char *city = getCity(a);
    char *country = getCountry(a);
    char *type = getType(a);

    size_t size = strlen(code) + strlen(name) + strlen(city) +
                     strlen(country) + strlen(type) + 16;

    char *attributes = malloc(size);
    if (!attributes) {
        free(code);
        free(name);
        free(city);
        free(country);
        free(type);
        return NULL;
    }

    snprintf(attributes, size, "%s,%s,%s,%s,%s",
             code, name, city, country, type);

    free(code);
    free(name);
    free(city);
    free(country);
    free(type);

    return attributes; 
}

void destroyAirportsManager(AirportsManager *t) {
    g_hash_table_destroy(t->table);
    free(t);
}