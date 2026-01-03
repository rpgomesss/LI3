#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include "queries.h"
#include "managers/flightsManager.h"
#include "managers/aircraftsManager.h"
#include "utils/datetime.h"

typedef struct q2{
    char *aircraft;
    char *manufacturer;
    char *model;
    int flight_count;
}Q2;

Q2 **query2(AircraftManager *am, int N, char *manufacturerFilter){
    char **ids = NULL;
    char **manufacturers = NULL;
    char **models = NULL;
    int *counts = NULL;
    int n = 0;

    getAircraftCounts(am, &ids, &manufacturers, &models, &counts, &n);

    Q2 **result = malloc(sizeof(Q2*) * N);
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

        Q2 *q = malloc(sizeof(Q2));
        q->aircraft_id = strdup(ids[max]);
        q->manufacturer = strdup(manufacturers[max]);
        q->model = strdup(models[max]);
        q->flightCount = counts[max];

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