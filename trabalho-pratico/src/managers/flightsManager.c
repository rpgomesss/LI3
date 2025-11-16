#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "entities/flights.h" 
#include "utils/datetime.h"
#include "utils/status.h"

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

typedef struct {
    char *origin;
    char *destination;
} FlightInfo;

typedef struct flightTable {
    DateRow *rows;     
    size_t count;     
    size_t capacity; 
    AircraftCount *aircrafts; 
    size_t aircraft_count;
    GHashTable *flightIndex;
} FlightTable;


void destroyFlightInfo(gpointer data) {
    if (!data) return;
    FlightInfo *fi = (FlightInfo*) data;
    free(fi->origin);
    free(fi->destination);
    free(fi);
}

void destroyFlightTable(FlightTable *t) {
    if (!t) return;

    for (size_t i = 0; i < t->count; i++) {
        for (size_t j = 0; j < t->rows[i].count; j++) {
            destroyFlight(t->rows[i].flights[j]);
        }
        free(t->rows[i].flights);
    }

    if (t->aircrafts) {
        for (size_t i = 0; i < t->aircraft_count; i++)
            free(t->aircrafts[i].aircraft);
        free(t->aircrafts);
    }
    if (t->flightIndex) g_hash_table_destroy(t->flightIndex);

    free(t->rows);
    free(t);
}

void freeAircraftCountHash(GHashTable *ht) {
    if (!ht) return;
    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, ht);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        free(key);
        free(value);
    }
    g_hash_table_destroy(ht);
}

FlightTable* createFlightTable() {
    FlightTable *t = malloc(sizeof(FlightTable));
    if (!t) return NULL;
    t->count = 0;
    t->capacity = 365;
    t->rows = calloc(t->capacity, sizeof(DateRow));
    t->aircrafts = NULL; 
    t->aircraft_count = 0;
    t->flightIndex = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, destroyFlightInfo);
    return t;
}

void addAircrafts(FlightTable *t, char **codes, int *counts, int n) { 
    if (!t || n <= 0 || !codes || !counts) return;

    if (t->aircrafts) {
        for (size_t i = 0; i < t->aircraft_count; i++)
            free(t->aircrafts[i].aircraft);
        free(t->aircrafts);
    }

    t->aircrafts = malloc(n * sizeof(AircraftCount));
    t->aircraft_count = n;

    for (int i = 0; i < n; i++) {
        t->aircrafts[i].aircraft = strdup(codes[i]);
        t->aircrafts[i].count = counts[i];
    }
}

int cmpAircraftCount(const void *a, const void *b) {
    const AircraftCount *aa = (const AircraftCount *)a;
    const AircraftCount *bb = (const AircraftCount *)b;

    if (aa->count != bb->count)
        return bb->count - aa->count; 

    return strcmp(aa->aircraft, bb->aircraft); 
}

void fillAircraftCounts(FlightTable *table, GHashTable *ht) {
    if (!table || !ht) return;

    size_t n = g_hash_table_size(ht);
    AircraftCount *arr = malloc(n * sizeof(AircraftCount));
    if (!arr) return;

    GHashTableIter iter;
    gpointer key, value;
    size_t i = 0;
    g_hash_table_iter_init(&iter, ht);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        arr[i].aircraft = strdup((char*)key);
        arr[i].count = *(int*)value;
        i++;
    }

    qsort(arr, n, sizeof(AircraftCount), cmpAircraftCount);

    if (table->aircrafts) {
        for (size_t j = 0; j < table->aircraft_count; j++)
            free(table->aircrafts[j].aircraft);
        free(table->aircrafts);
    }

    table->aircrafts = arr;
    table->aircraft_count = n;
}

AircraftCount* getAircrafts(FlightTable *t, size_t *outCount) {
    if (!t || !outCount || t->aircraft_count == 0) {
        if (outCount) *outCount = 0;
        return NULL;
    }

    *outCount = t->aircraft_count;
    AircraftCount *copy = malloc(t->aircraft_count * sizeof(AircraftCount));
    if (!copy) {
        *outCount = 0;
        return NULL;
    }

    for (size_t i = 0; i < t->aircraft_count; i++) {
        copy[i].aircraft = strdup(t->aircrafts[i].aircraft);
        copy[i].count = t->aircrafts[i].count;
    }

    return copy;
}

AircraftCount* getFirstAircrafts(FlightTable *t, int n, size_t *outCount) {
    if (!t || !outCount || n <= 0 || t->aircraft_count == 0) {
        if (outCount) *outCount = 0;
        return NULL;
    }

    if ((size_t)n > t->aircraft_count) n = (int)t->aircraft_count;

    *outCount = n;
    AircraftCount *copy = malloc(n * sizeof(AircraftCount));
    if (!copy) {
        *outCount = 0;
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        copy[i].aircraft = strdup(t->aircrafts[i].aircraft);
        copy[i].count = t->aircrafts[i].count;
    }

    return copy;
}

void freeAircrafts(AircraftCount *ac, size_t count) {
    if (!ac) return;
    for (size_t i = 0; i < count; i++)
        free(ac[i].aircraft);
    free(ac);
}

int getAircraftCount(FlightTable *table) {
    if (!table) return 0;
    return table->aircraft_count;
}

char* getAircraftId(AircraftCount *ac, size_t index) {
    if (!ac) return NULL;
    return ac[index].aircraft;
}

int getAircraftCountValue(AircraftCount *ac, size_t index) {
    if (!ac) return 0;
    return ac[index].count;
}

int existsFlight(FlightTable *t, char *flight_id) {
    return g_hash_table_contains(t->flightIndex, flight_id);
}

FlightInfo* getFlightInfo(FlightTable *t, char *flight_id) {
    return g_hash_table_lookup(t->flightIndex, flight_id);
}

int conectedFlights(FlightTable *t, char *id1, char *id2) {
    FlightInfo *f1 = getFlightInfo(t, id1);
    FlightInfo *f2 = getFlightInfo(t, id2);
    if (!f1 || !f2) return 0;
    return strcmp(f1->destination, f2->origin) == 0;
}

void incrementAircraftCount(GHashTable *ht, const char *aircraft) {
    if (!ht || !aircraft) return;

    gpointer value = g_hash_table_lookup(ht, aircraft);
    if (!value) {
        int *count = malloc(sizeof(int));
        *count = 1;
        g_hash_table_insert(ht, strdup(aircraft), count);
    } else {
        int *count = (int*)value;
        (*count)++;
    }
}

int binarySearchDate(FlightTable *t, Datetime d) {
    int left = 0, right = (int)t->count - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = compareDates(t->rows[mid].date, d);
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -left - 1; 
}

char** findFlightsBetween(FlightTable *t, Datetime start, Datetime end, size_t *outCount) {
    if (!t || !outCount || t->count == 0) return NULL;
    *outCount = 0;

    int startIdx = binarySearchDate(t, start);
    if (startIdx < 0) startIdx = -startIdx - 1;
    int endIdx = binarySearchDate(t, end);
    if (endIdx < 0) endIdx = -endIdx - 2;
    if (startIdx > endIdx) {
        return NULL;
    }
    size_t total = 0;
    for (int i = startIdx; i <= endIdx; i++) {
        total += t->rows[i].count;
    }
    if (total == 0) return NULL;
    char **airports = malloc(total * sizeof(char*));
    if (!airports) return NULL;
    size_t idx = 0;
    for (int i = startIdx; i <= endIdx; i++) {
        for (size_t j = 0; j < t->rows[i].count; j++) {
            Flight *f = t->rows[i].flights[j];
            airports[idx++] = getOrigin(f);
        }
    }
    *outCount = total;
    return airports;
}

void insertFlight(FlightTable *t, Flight *f) {
    if (!t || !f ) return; 

    FlightInfo *info = malloc(sizeof(FlightInfo));
    info->origin = getOrigin(f); 
    info->destination = getDestination(f); 
    g_hash_table_insert(t->flightIndex, getFlightId(f), info);


    if (getStatus(f) == CANCELLED) {
        destroyFlight(f);
        return;
    }
    Datetime d = getActualDeparture(f);
    int idx = binarySearchDate(t, d);

    if (idx >= 0) {
        DateRow *r = &t->rows[idx];
        if (r->count == r->capacity) {
            r->capacity *= 2;
            r->flights = realloc(r->flights, r->capacity * sizeof(Flight*));
        }
        r->flights[r->count++] = f;
        return;
    }

    idx = -idx - 1;
    if (t->count == t->capacity) {
        t->capacity *= 2;
        t->rows = realloc(t->rows, t->capacity * sizeof(DateRow));
    }
    memmove(&t->rows[idx + 1], &t->rows[idx], (t->count - idx) * sizeof(DateRow));
    DateRow *newRow = &t->rows[idx];
    newRow->date = d;
    newRow->capacity = 512;
    newRow->count = 1;
    newRow->flights = malloc(newRow->capacity * sizeof(Flight*));
    newRow->flights[0] = f;
    t->count++;
}

void newFlight(FlightTable* t, char* id, Datetime actual_departure, Datetime arrival,
                  char* origin, char* destination,
                  char* aircraft, char* airline,
                  char* tracking_url, Status status, int gate) {

    Flight* f = createFlight();
    if (!f) return;

    setFlightId(f, id ? id : "");
    setActualDeparture(f, actual_departure);
    setArrival(f, arrival);
    setOrigin(f, origin ? origin : "");
    setDestination(f, destination ? destination : "");
    setAircraft(f, aircraft ? aircraft : "");
    setAirline(f, airline ? airline : "");
    setTrackingUrl(f, tracking_url ? tracking_url : "");
    setStatus(f, status);
    setGate(f, gate);
    
    insertFlight(t, f);
}
