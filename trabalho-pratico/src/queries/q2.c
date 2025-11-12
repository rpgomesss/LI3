#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include "queries.h"
#include "gestores/gestorVoos.h"
#include "gestores/gestorAeronaves.h"

typedef struct datetime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Datetime;

typedef struct {
    Datetime date;    
    Flight **flights;  
    size_t count;     
    size_t capacity;   
} DateRow;

typedef struct AircraftCount {
    char *aircraft;
    int count;
} AircraftCount;

typedef struct flightTable {
    DateRow *rows;     
    size_t count;     
    size_t capacity; 
    AircraftCount *aircrafts; 
    size_t aircraft_count;
} FlightTable;

char* query2(char* n, char* manufacturer, FlightTable* f, GHashTable* arnvs) {
    if (!f || !n || !arnvs) return NULL;

    int N = atoi(n);
    if (N <= 0) return NULL;
    size_t count = f->aircraft_count;
    if (count == 0) return NULL;

    char **lines = malloc(count * sizeof(char*));
    if (!lines) return NULL;
    int added = 0;

    for (size_t i = 0; i < count && added < N; i++) {
        AircraftCount ac = f->aircrafts[i];

        if (manufacturer) {
            char* m = getManufacturerFromHash(arnvs, ac.aircraft);
            if (!m || strcmp(m, manufacturer) != 0) {free(m); continue;}
            free(m);
        }

        char *base = getAircraftString(arnvs, ac.aircraft);
        if (!base) continue;

        size_t len = strlen(base) + 16; 
        char *line = malloc(len);
        if (!line) { free(base); continue; }

        snprintf(line, len, "%s,%d", base, ac.count);
        free(base);

        lines[added++] = line;
    }

    if (added == 0) {
        free(lines);
        return NULL;
    }

    size_t totalLen = 0;
    for (int i = 0; i < added; i++)
        totalLen += strlen(lines[i]) + 1; // +1 para '\n'

    char *result = malloc(totalLen + 1);
    if (!result) {
        for (int i = 0; i < added; i++) free(lines[i]);
        free(lines);
        return NULL;
    }

    result[0] = '\0';
    int i;
    for (i = 0; i < added-1; i++) {
        strcat(result, lines[i]);
        strcat(result, "\n");
        free(lines[i]);
    }
    strcat(result, lines[i]);
    free(lines[i]);

    free(lines);
    return result;
}
