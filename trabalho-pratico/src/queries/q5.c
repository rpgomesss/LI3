#include "queries.h"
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

    int offset = 0;

    for (guint i = 0; i < q5->results->len; i++) {
        QueryResult5Line *line = &g_array_index(q5->results, QueryResult5Line, i);

        snprintf(output, size, "%s%c%d%c%.3f\n",
            line->airline,separator,
            line->delayedFlights,separator,
            line->avgDelay
        );

    }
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

QueryResult5* query5(AirlineStatsManager *m, int N) {
    if (!m || N <= 0) return NULL; 

    int total = airlineStatsSize(m);
    int limit = MIN(N, total);

    QueryResult5 *q5 = createQueryResult5();
    if (!q5) return NULL;

    for (int i = 0; i < limit; i++) {
        AirlineStats *as = getAirlineStats(m, i);
        if (!as) continue;

        QueryResult5Line line = {
            .airline = getAirlineAS(as),
            .delayedFlights = getDelayedCount(as),
            .avgDelay = getAvgDelay(as),
        };

        g_array_append_val(q5->results, line);
    }

    return q5;
}
