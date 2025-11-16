#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include "queries.h"
#include "managers/flightsManager.h"
#include "managers/aircraftsManager.h"
#include "utils/datetime.h"

char* query2(char* n, char* manufacturer, FlightTable* f, GHashTable* arnvs) {
    if (!f || !n || !arnvs) return strdup("");
    int N = atoi(n);
    if (N <= 0) return strdup("");

    size_t totalAircrafts;
    AircraftCount* aircrafts = getAircrafts(f, &totalAircrafts);
    if (!aircrafts || totalAircrafts == 0) { freeAircrafts(aircrafts, totalAircrafts); return strdup(""); }
    char **lines = malloc(N * sizeof(char*)); 
    if (!lines) { freeAircrafts(aircrafts, totalAircrafts); return strdup(""); }
    int added = 0;

    for (size_t i = 0; i < totalAircrafts && added < N; i++) {
        char *aircraft_id = getAircraftId(aircrafts, i);
        int aircraft_count = getAircraftCountValue(aircrafts, i);
        if (manufacturer) {
            char* m = getManufacturerFromHash(arnvs, aircraft_id);
            if (!m || strcmp(m, manufacturer) != 0) { free(m); continue; }
            free(m);
        }
        char *base = getAircraftString(arnvs, aircraft_id);
        if (!base) continue;
        size_t len = strlen(base) + 16;
        char *line = malloc(len);
        if (!line) { free(base); continue; }
        snprintf(line, len, "%s,%d", base, aircraft_count);
        free(base);
        lines[added++] = line;
    }
    freeAircrafts(aircrafts, totalAircrafts);

    if (added == 0) {
        free(lines);
        return strdup("");
    }
    size_t totalLen = 0;
    for (int i = 0; i < added; i++)
        totalLen += strlen(lines[i]) + 1;
    char *result = malloc(totalLen + 1);
    if (!result) {
        for (int i = 0; i < added; i++) free(lines[i]);
        free(lines);
        return strdup("");
    }
    result[0] = '\0';
    for (int i = 0; i < added-1; i++) {
        strcat(result, lines[i]);
        strcat(result, "\n");
        free(lines[i]);
    }
    strcat(result, lines[added-1]);
    free(lines[added-1]);
    free(lines);

    return result;
}
