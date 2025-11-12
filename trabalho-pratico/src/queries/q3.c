#include <glib.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "queries.h"
#include "gestores/gestorVoos.h"
#include "gestores/gestorAeroportos.h"

typedef struct datetime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Datetime;

Datetime stringToDatetime (char* date) {
    Datetime dt;
    sscanf(date, "%d-%d-%d %d:%d",
           &dt.year, &dt.month, &dt.day,
           &dt.hour, &dt.minute);
    return dt;
}

char* mostFrequentString(char **arr, size_t* c) {
    if (!arr || c == 0) return NULL;
    int count = *c;
    GHashTable *freq = g_hash_table_new_full(g_str_hash, g_str_equal, free, free);

    for (int i = 0; i < count; i++) {
        if (!arr[i]) continue;

        int *pCount = g_hash_table_lookup(freq, arr[i]);
        if (pCount) {
            (*pCount)++;
        } else {
            int *newCount = malloc(sizeof(int));
            *newCount = 1;
            g_hash_table_insert(freq, strdup(arr[i]), newCount); 
        }
    }

    GHashTableIter iter;
    gpointer key, value;
    char *mostFrequent = NULL;
    int maxCount = 0;

    g_hash_table_iter_init(&iter, freq);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        int countVal = *(int *)value;
        if (countVal > maxCount || (countVal == maxCount && mostFrequent && strcmp((char *)key, mostFrequent) < 0)) {
            maxCount = countVal;
            mostFrequent = key;
        }
    }

    char *result = mostFrequent ? strdup(mostFrequent) : NULL;
    *c = maxCount;
    g_hash_table_destroy(freq);
    return result;
}

char* query3 (char* initial_date, char* final_date, FlightTable* f, GHashTable* arprt) { 
    size_t count = 0;
    char** r = findFlightsBetween(f, stringToDatetime(initial_date), stringToDatetime(final_date), &count);

    if (!r || count == 0) {
        if (r) free(r);      
        return strdup("");
    }

    size_t origCount = count;     
    char *code = mostFrequentString(r, &count); 

    if (!code) {
        for (size_t i = 0; i < origCount; i++) free(r[i]);
        free(r);
        return strdup("");
    }

    char *airportStr = procuraHashTable_Aeroporto(arprt, code);
    if (!airportStr) {
        free(code);
        for (size_t i = 0; i < origCount; i++) free(r[i]);
        free(r);
        return strdup("");
    }

    char *airportCopy = strdup(airportStr);
    free(airportStr); // ...
    if (!airportCopy) {
        free(code);
        for (size_t i = 0; i < origCount; i++) free(r[i]);
        free(r);
        return strdup("");
    }

    char* lastComma = strrchr(airportCopy, ',');
    if (lastComma) *lastComma = '\0';

    size_t len = strlen(airportCopy) + 32; 
    char* final = malloc(len);
    if (!final) {
        free(airportCopy);
        free(code);
        for (size_t i = 0; i < origCount; i++) free(r[i]);
        free(r);
        return strdup("");
    }
    snprintf(final, len, "%s,%zu", airportCopy, (size_t)count);

    free(airportCopy);
    free(code);
    for (size_t i = 0; i < origCount; i++) free(r[i]);
    free(r);

    return final; 
}