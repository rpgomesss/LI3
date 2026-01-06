#include "managers/airportsManager.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>


struct airportsManager {
    GHashTable *table;
};

static void destroyAirportWrapper(gpointer airport){
    Airport *a = (Airport*) airport;
    destroyAirport(a);
}

AirportsManager* createAirportsManager(){
    AirportsManager *manager = malloc(sizeof(AirportsManager));
    manager->table = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        free,              
        destroyAirportWrapper    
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

void destroyAirportsManager(AirportsManager *t) {
    g_hash_table_destroy(t->table);
    free(t);
}

int getAirportsManagerData(AirportsManager *t, const char *code,
    char *out_code, char *out_name, char *out_city, char *out_country,
    char *out_type, int *out_arrivals, int *out_departures) 
    {
    Airport *a = g_hash_table_lookup(t->table, code);
    if (!a) return 0;

    if (out_code)       out_code = getCode(a);
    if (out_name)       out_name = getName(a);
    if (out_city)       out_city = getCity(a);
    if (out_country)    out_country = getCountry(a);
    if (out_type)       out_type = getType(a);
    if (out_arrivals)   *out_arrivals = getArrivalPassengers(a);
    if (out_departures) *out_departures = getDeparturePassengers(a);

    return 1;
}


void incrementADCounts(AirportsManager *t, char *origin, char *destination) {
    if (!t || !origin || !destination) return;

    Airport *orig = g_hash_table_lookup(t->table, origin);
    if (orig) {
        addDeparturePassengers(orig);
    }

    Airport *dest = g_hash_table_lookup(t->table, destination);
    if (dest) {
        addArrivalPassengers(dest);
    }
}

char* getAirportName(AirportsManager *m, const char *code) {
    if (!m || !code) return NULL;

    Airport *a = g_hash_table_lookup(m->table, code);
    if (!a) return NULL;

    return getName(a);   
}

char* getAirportCity(AirportsManager *m, const char *code) {
    if (!m || !code) return NULL;

    Airport *a = g_hash_table_lookup(m->table, code);
    if (!a) return NULL;

    return getCity(a);
}

char* getAirportCountry(AirportsManager *m, const char *code) {
    if (!m || !code) return NULL;

    Airport *a = g_hash_table_lookup(m->table, code);
    if (!a) return NULL;

    return getCountry(a);
}
