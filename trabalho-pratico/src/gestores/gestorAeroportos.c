#include "../../include/gestores/gestorAeroportos.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>

GHashTable *createHashTable_Aeroporto(){
    GHashTable *aeroportos = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        free,              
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
    g_hash_table_insert(t, strdup(code),a);
}

char *procuraHashTable_Aeroporto(GHashTable *t, const char *key) {
    Aeroporto *a = g_hash_table_lookup(t, key);
    if (!a) return NULL; // não encontrado


    char *code = getCode(a);
    char *name = getName(a);
    char *city = getCity(a);
    char *country = getCountry(a);
    //char *icao = getIcao(a);
    char *type = getType(a);

    // Buffers temporários para latitude e longitude
/*     char lat[11], lon[12];
    snprintf(lat, sizeof(lat), "%.8f", getLatitude(a));
    snprintf(lon, sizeof(lon), "%.8f", getLongitude(a)); */

    // Estimativa de tamanho da string final (segura)
    size_t tamanho = strlen(code) + strlen(name) + strlen(city) + strlen(country)
                   + /* strlen(lat) + strlen(lon) + strlen(icao) */ + strlen(type) + 16;

    char *atributos = malloc(tamanho);
    if (!atributos) return NULL;

    // Construir a linha CSV
    snprintf(atributos, tamanho, "%s,%s,%s,%s,%s,%s",
             code, name , city, country,
             /* lat, lon, icao */ type);

    free(code);
    free(name);
    free(city);
    free(country);
    //free(icao);
    free(type);

    return atributos; 
}

void destroyHashTable_Aeroporto(GHashTable *t) {
    g_hash_table_destroy(t);
}

