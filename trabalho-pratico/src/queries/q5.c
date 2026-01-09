#include <stdio.h>
#include "queries.h"
#include "managers/flightsManager.h"

#define MIN(a,b) (((a) < (b)) ? (a) : (b))

typedef struct queryresult5line {
    char *airline;
    int delayedFlights;
    double avgDelay;
} QueryResult5Line;

typedef struct queryresult5 {
    GArray *results;
} QueryResult5;

void formatQuery5(QueryResult5 *q5, char *output, int size, char separator) {
    if (!q5 || !q5->results || !output ) return;

    guint i;
    for (i = 0; i < q5->results->len-1; i++) {
        QueryResult5Line *line = &g_array_index(q5->results, QueryResult5Line, i);

        snprintf(
            output + strlen(output),
            size - strlen(output),
            "%s%c%d%c%.3f\n",
            line->airline, separator,
            line->delayedFlights, separator,
            line->avgDelay
        );
    }

    QueryResult5Line *line = &g_array_index(q5->results, QueryResult5Line, i);
    snprintf(
        output + strlen(output),
        size - strlen(output),
        "%s%c%d%c%.3f",
        line->airline, separator,
        line->delayedFlights, separator,
        line->avgDelay
    );

}

QueryResult5* createQueryResult5(void) {
    QueryResult5 *q5 = malloc(sizeof(QueryResult5));
    if (!q5) return NULL;

    q5->results = g_array_new(FALSE, FALSE, sizeof(QueryResult5Line));
    return q5;
}

void freeQueryResult5(QueryResult5 *q5) {
    if (!q5) return;

    for (guint i = 0; i < q5->results->len; i++) {
        QueryResult5Line *l = &g_array_index(q5->results, QueryResult5Line, i);
        free(l->airline);
    }

    g_array_free(q5->results, TRUE);
    free(q5);
}

QueryResult5* query5(FlightsManager *m, int N) {
    if (!m || N <= 0) return NULL; 

    int total = airlineStatsSize(m);
    int limit = MIN(N, total);

    QueryResult5 *q5 = createQueryResult5();
    if (!q5) return NULL;

    for (int i = 0; i < limit; i++) {
        QueryResult5Line line = {
            .airline = strdup(getFlightsManagerAirline(m, i)),
            .delayedFlights = getFlightsManagerDelayedCount(m, i),
            .avgDelay = getFlightsManagerAvgDelay(m, i),
        };

        g_array_append_val(q5->results, line);
    }

    return q5;
}
