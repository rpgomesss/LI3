#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include "queries.h"
#include "managers/flightsManager.h"
#include "managers/aircraftsManager.h"
#include "utils/datetime.h"

typedef struct queryresult2{
    char *aircraft;
    char *manufacturer;
    char *model;
    int flight_count;
}QueryResult2;

void formatQuery2(QueryResult2 **q2, int N, char *output, int size, char separator) {
    if (!q2 || !output || size <= 0) return;

    int offset = 0;

    for (int i = 0; i < N; i++) {
        QueryResult2 *q = q2[i];
        if (!q) continue;

        const char *aircraft     = q->aircraft     ? q->aircraft     : "";
        const char *manufacturer = q->manufacturer ? q->manufacturer : "";
        const char *model        = q->model        ? q->model        : "";

        int remaining = size - offset;
        if (remaining <= 0) break;

        int written;

        if (i < N - 1) {
            // Todas menos a última → com \n
            written = snprintf(
                output + offset, remaining,
                "%s%c%s%c%s%c%d\n",
                aircraft, separator,
                manufacturer, separator,
                model, separator,
                q->flight_count
            );
        } else {
            // Última linha → sem \n
            written = snprintf(
                output + offset, remaining,
                "%s%c%s%c%s%c%d",
                aircraft, separator,
                manufacturer, separator,
                model, separator,
                q->flight_count
            );
        }

        if (written < 0) break;
        offset += written;

        if (offset >= size) break;
    }
}

void freeQueryResult2(QueryResult2 **q2, int N) {
    if (!q2) return;

    for (int i = 0; i<N ; i++) {
        if (!q2[i]) continue;
        free(q2[i]->aircraft);
        free(q2[i]->manufacturer);
        free(q2[i]->model);
        free(q2[i]);
    }

    free(q2);
}

QueryResult2 **query2(AircraftsManager *am, int N, char *manufacturerFilter){
    char **ids = NULL;
    char **manufacturers = NULL;
    char **models = NULL;
    int *counts = NULL;
    int n = 0;

    getAircraftCounts(am, &ids, &manufacturers, &models, &counts, &n);

    QueryResult2 **result = calloc(N, sizeof(QueryResult2*));
    int used = 0;

    while (used < N) {
        int max = -1;

        for (int i = 0; i < n; i++) {
            if (counts[i] < 0)
                continue;

            if (manufacturerFilter && strcmp(manufacturers[i], manufacturerFilter) != 0)
                continue;

            if (max == -1 || counts[i] > counts[max] || (counts[i] == counts[max] && strcmp(ids[i], ids[max]) < 0)) {
                max = i;
            }
        }

        if (max == -1)
            break;

        QueryResult2 *q = malloc(sizeof(QueryResult2));
        q->aircraft = strdup(ids[max]);
        q->manufacturer = strdup(manufacturers[max]);
        q->model = strdup(models[max]);
        q->flight_count = counts[max];

        result[used++] = q;

        counts[max] = -1;
    }

    for (int i = 0; i < n; i++) {
        free(ids[i]);
        free(manufacturers[i]);
        free(models[i]);
    }

    free(ids);
    free(manufacturers);
    free(models);
    free(counts);

    return result;
}