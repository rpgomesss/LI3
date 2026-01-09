#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include <math.h>

#include "managers/flightsManager.h"
#include "managers/aircraftsManager.h"
#include "entities/flights.h"
#include "utils/status.h"
#include "utils/datetime.h"
#include "utils/date.h"


struct flightsmanager {
    GHashTable* flights;            // flight_id → Flight*
    GTree* departures_by_day;       // int date → GHashTable(code → int*)
    AirlineStatsManager* stats;     // Estrutura para Q5
};

/* ------------------------------------------------------------------------- */
/* Helpers                                                                    */
/* ------------------------------------------------------------------------- */

static int* int_alloc(int v) {
    int* p = malloc(sizeof(int));
    if (p) *p = v;
    return p;
}

static void int_free(gpointer data) {
    free(data);
}

/* YYYY-MM-DD → int YYYYMMDD */
static int date_to_int_format(const char* iso) {
    int y, m, d;
    sscanf(iso, "%4d-%2d-%2d", &y, &m, &d);
    return y * 10000 + m * 100 + d;
}

static gint compare_ints(gconstpointer a, gconstpointer b, gpointer user_data) {
    (void)user_data;
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    return ia - ib;
}

/* ------------------------------------------------------------------------- */
/* Delay stats (Q5)                                                           */
/* ------------------------------------------------------------------------- */

typedef struct airlineStats {
    char *airline;
    int delayedCount;
    double totalDelayMinutes;
    double avgDelay;
} AirlineStats;

typedef struct airlineStatsManager {
    GHashTable *table;
    GArray *sortedArray;
} AirlineStatsManager;

static void destroyAirlineStats(gpointer airlineStats) {
    AirlineStats *as = (AirlineStats*) airlineStats;
    free(as->airline);
    free(as);
}

static int compareAirlineStats(gconstpointer a, gconstpointer b) {
    AirlineStats *as1 = (AirlineStats*)a;
    AirlineStats *as2 = (AirlineStats*)b;
    
    if (as1->avgDelay > as2->avgDelay) return -1;
    if (as1->avgDelay < as2->avgDelay) return 1;
    
    return strcmp(as1->airline, as2->airline);
}

AirlineStatsManager* createAirlineStatsManager() {
    AirlineStatsManager *m = malloc(sizeof(AirlineStatsManager));
    m->table = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        free,              
        destroyAirlineStats    
    );
    m->sortedArray = NULL;
    return m;
}

void destroyAirlineStatsManager(AirlineStatsManager *m) {
    if (m->sortedArray) {
        for (guint i = 0; i < m->sortedArray->len; i++) {
            AirlineStats *as = &g_array_index(m->sortedArray, AirlineStats, i);
            free(as->airline);
        }
        g_array_free(m->sortedArray, TRUE);
    }
    free(m);
}

void addDelayedFlight(AirlineStatsManager *m, char *airline, double delayMinutes) {
    AirlineStats *as = g_hash_table_lookup(m->table, airline);
    if (!as) {
        as = malloc(sizeof(AirlineStats));
        as->airline = strdup(airline);
        as->delayedCount = 0;
        as->totalDelayMinutes = 0.0;
        as->avgDelay = 0.0;
        g_hash_table_insert(m->table, strdup(airline), as);
    }
    as->delayedCount++;
    as->totalDelayMinutes += delayMinutes;
}

void finalizeAirlineStats(FlightsManager *m) {
    if (!m || !(m->stats->table)) return;

    m->stats->sortedArray = g_array_new(FALSE, FALSE, sizeof(AirlineStats));

    GHashTableIter iter;
    gpointer key, value;

    g_hash_table_iter_init(&iter, m->stats->table);
    while (g_hash_table_iter_next(&iter, &key, &value)) {

        AirlineStats *asHash = value;

        double avg = asHash->totalDelayMinutes / asHash->delayedCount;
        double avgRounded = round(avg * 1000.0) / 1000.0;

        AirlineStats copy = {
            .airline = strdup(asHash->airline),
            .delayedCount = asHash->delayedCount,
            .totalDelayMinutes = 0.0,   
            .avgDelay = avgRounded
        };

        g_array_append_val(m->stats->sortedArray, copy);
    }

    g_array_sort(m->stats->sortedArray, compareAirlineStats);

    g_hash_table_destroy(m->stats->table);
    m->stats->table = NULL;
}

int airlineStatsSize(FlightsManager *fm) {
    if (!fm || !fm->stats || !fm->stats->sortedArray)
        return 0;

    return fm->stats->sortedArray->len;
}


static AirlineStats *getAirlineStatsAt(FlightsManager *fm, int index) {
    if (!fm || !fm->stats || !fm->stats->sortedArray)
        return NULL;

    if (index < 0 || index >= (int)fm->stats->sortedArray->len)
        return NULL;

    return &g_array_index(
        fm->stats->sortedArray,
        AirlineStats,
        index
    );
}

const char *getFlightsManagerAirline(FlightsManager *fm, int index) {
    AirlineStats *as = getAirlineStatsAt(fm, index);
    return as ? as->airline : NULL;
}

int getFlightsManagerDelayedCount(FlightsManager *fm, int index) {
    AirlineStats *as = getAirlineStatsAt(fm, index);
    return as ? as->delayedCount : 0;
}

double getFlightsManagerAvgDelay(FlightsManager *fm, int index) {
    AirlineStats *as = getAirlineStatsAt(fm, index);
    return as ? as->avgDelay : 0.0;
}

/* ------------------------------------------------------------------------- */
/* FlightManager                                                              */
/* ------------------------------------------------------------------------- */


/* destroy inner hash table (airport → int*) */
static void destroy_day_table(gpointer data) {
    if (data)
        g_hash_table_destroy((GHashTable*)data);
}

/* ------------------------------------------------------------------------- */
/* Creation / Destruction                                                     */
/* ------------------------------------------------------------------------- */
static void destroyFlightWrapper(void *f) {
    destroyFlight((Flight *) f);
}

FlightsManager* createFlightsManager() {
    FlightsManager* m = malloc(sizeof(FlightsManager));
    if (!m) return NULL;

    m->flights = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        destroyFlightWrapper
    );    
    m->departures_by_day = g_tree_new_full(
        compare_ints,
        NULL,
        g_free,
        destroy_day_table
    );
    m->stats = createAirlineStatsManager();

    return m;
}

Date* getFlightDeparture(FlightsManager* flights, char* flight_id) {
    if (!flights || !flight_id) return NULL;

    Flight* f = g_hash_table_lookup(flights->flights, flight_id);
    if (!f) return NULL;

    Datetime* dt = getDeparture(f);  
    if (!dt) return NULL;

    char* dt_str = datetimeToString(dt);
    if (!dt_str) return NULL;

    dt_str[10] = '\0';

    Date* d = parse_date(dt_str);

    free(dt_str);
    return d;
}

char* getFlightOrigin(FlightsManager* m, const char* flight_id) {
    if (!m || !flight_id) return NULL;

    Flight* f = g_hash_table_lookup(m->flights, flight_id);
    if (!f) return NULL;

    return getOrigin(f); 
}

Status* getFlightStatus(FlightsManager* m, const char* flight_id){
    if (!m || !flight_id) return NULL;
    Flight* f = g_hash_table_lookup(m->flights, flight_id);
    if (!f) return NULL;

    return getStatus(f); 
}

char* getFlightDestination(FlightsManager* m, const char* flight_id) {
    if (!m || !flight_id) return NULL;

    Flight* f = g_hash_table_lookup(m->flights, flight_id);
    if (!f) return NULL;

    return getDestination(f); 
}

int existsFlight(FlightsManager* m, char* flight_id) {
    if (!m || !flight_id) return 0;
    return g_hash_table_contains(m->flights, flight_id);
}

int connectedFlights(FlightsManager* m, char* flight_id1, char* flight_id2) {

    Flight* f1 = g_hash_table_lookup(m->flights, flight_id1);
    Flight* f2 = g_hash_table_lookup(m->flights, flight_id2);
    char* dest1 = getDestination(f1);
    char* orig2 = getOrigin(f2);
    if (!dest1 || !orig2) {
        free(dest1);
        free(orig2);
        return 0;
    }

    int result = strcmp(dest1, orig2) == 0;
    free(dest1);
    free(orig2);

    return result;
}

/* ------------------------------------------------------------------------- */
/* Add flight                                                                 */
/* ------------------------------------------------------------------------- */

void newFlight(FlightsManager* m, AircraftsManager* am, char* id, Datetime* actual_departure, 
               Datetime* departure, Datetime* arrival,
               char* origin, char* destination,
               char* aircraft, char* airline,
               Status* status, int gate){

    Flight* flight = createFlight(); 
    if (!flight) return;
    setFlightId(flight, id);
    setActualDeparture(flight, actual_departure);
    setDeparture(flight, departure);
    setArrival(flight, arrival);
    setGate(flight, gate);
    setStatus(flight, status);
    setOrigin(flight, origin);
    setDestination(flight, destination);
    setAircraft(flight, aircraft);
    setAirline(flight, airline);

    g_hash_table_insert(m->flights, g_strdup(id), flight);

    /* ---------------- Q3: departures ---------------- */
    if (!isCancelled(status)) { // função para implementar no modulo status
        
        /* Q2 – atualizar AircraftsManager */
        if (am && aircraft) { // ou apenas aircraft
            incrementAircraftFlight(am, aircraft, getAircraftManagerManufacturer(am, aircraft), getAircraftManagerModel(am, aircraft));
        } 

        if (origin) {
            int* date_key = malloc(sizeof(int));
            *date_key = date_to_int(actual_departure); // date

            GHashTable* day =
                g_tree_lookup(m->departures_by_day, date_key);

            if (!day) {
                day = g_hash_table_new_full(
                    g_str_hash, g_str_equal, g_free, int_free
                );
                g_tree_insert(m->departures_by_day, date_key, day);
            } else {
                free(date_key);
            }

            int* cnt = g_hash_table_lookup(day, origin);
            if (!cnt) {
                g_hash_table_insert(day, g_strdup(origin), int_alloc(1));
            } else {
                (*cnt)++;
            }
        }
    }

    /* ---------------- Q5: delays ---------------- */
    if (isDelayed(status)) {
        if (airline) {
            int delay = calculateDelayMinutes(departure, actual_departure); // datetime 
            if (delay > 0) {
                addDelayedFlight(m->stats, airline, delay);
            }
        }
    }
}

/* ------------------------------------------------------------------------- */
/* Q3 – Top airport between dates                                             */
/* ------------------------------------------------------------------------- */

typedef struct {
    int begin;
    int end;
    GHashTable* totals;
} Q3Ctx;

static gboolean q3_accumulate(gpointer key, gpointer value, gpointer data) {
    int date = *(int*)key;
    Q3Ctx* ctx = data;

    if (date < ctx->begin || date > ctx->end)
        return FALSE;

    GHashTable* day = value;
    GHashTableIter it;
    gpointer k, v;

    g_hash_table_iter_init(&it, day);
    while (g_hash_table_iter_next(&it, &k, &v)) {
        char* code = k;
        int* cnt = v;

        int* total = g_hash_table_lookup(ctx->totals, code);
        if (!total)
            g_hash_table_insert(ctx->totals, g_strdup(code), int_alloc(*cnt));
        else
            *total += *cnt;
    }

    return FALSE;
}

int getTopAirportByDepartures(FlightsManager* m,
                             const char* begin,
                             const char* end,
                             char* out_code,
                             int* out_count) {
    if (!m) return 0;

    int b = date_to_int_format(begin);
    int e = date_to_int_format(end);

    GHashTable* totals =
        g_hash_table_new_full(g_str_hash, g_str_equal, g_free, int_free);

    Q3Ctx ctx = { b, e, totals };

    g_tree_foreach(m->departures_by_day, q3_accumulate, &ctx);

    char best[8] = "";
    int best_count = 0;

    GHashTableIter it;
    gpointer k, v;
    g_hash_table_iter_init(&it, totals);

    while (g_hash_table_iter_next(&it, &k, &v)) {
        char* code = k;
        int cnt = *(int*)v;

        if (cnt > best_count ||
            (cnt == best_count && strcmp(code, best) < 0)) {
            best_count = cnt;
            strcpy(best, code);
        }
    }

    g_hash_table_destroy(totals);

    if (best_count == 0) return 0;

    strcpy(out_code, best);
    *out_count = best_count;
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Cleanup                                                                    */
/* ------------------------------------------------------------------------- */

void freeFlightsManager(FlightsManager* m) {
    if (!m) return;

    g_hash_table_destroy(m->flights);
    g_tree_destroy(m->departures_by_day);
    destroyAirlineStatsManager(m->stats);

    free(m);
}