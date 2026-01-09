#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "entities/passengers.h"
#include "utils/date.h"

typedef struct codeCount{
    char *code;
    int count;
} CodeCount;

typedef struct nationalityData{
    GHashTable *airportsAndCountData;
}NationalityData;




// -----------------------------------------------------------------




typedef struct {
    char *documentNumber;
    double totalSpent;
} PassengerWeekTotal;

typedef struct {
    GArray *top10;
} WeekTop10;




// -----------------------------------------------------------------




typedef struct passengersmanager{
    GHashTable *passengers;
    //
    //q6
    GHashTable *nationalities;
    //q4
    GHashTable *weeks;
}PassengersManager;




// -----------------------------------------------------------------

void freeNationalityData(NationalityData *data) {
    g_hash_table_destroy(data->airportsAndCountData);
    free(data);
}

void freeWeekTop10(WeekTop10 *week) {
    if (!week) return;
    
    // Free all document numbers in the array
    for (guint i = 0; i < week->top10->len; i++) {
        PassengerWeekTotal *p = &g_array_index(week->top10, PassengerWeekTotal, i);
        g_free(p->documentNumber);
    }
    
    g_array_free(week->top10, TRUE);
    free(week);
}

static void destroyPassengerWrapper(void *p) {
    freePassenger((Passenger *) p);
}

PassengersManager *createPassengersManager() {
    PassengersManager *p = malloc(sizeof(PassengersManager));

    p->passengers = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        destroyPassengerWrapper
    );
    

    p->nationalities = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)freeNationalityData
    );

    p->weeks = g_hash_table_new_full(
        g_direct_hash,      // Changed from g_int_hash
        g_direct_equal,     // Changed from g_int_equal
        NULL,               // No need to free the key (it's not allocated)
        (GDestroyNotify)freeWeekTop10  // Add cleanup function
    );

    return p;
}




// -----------------------------------------------------------------


void addPassengers(PassengersManager *m, char *doc, char *fn, char *ln, char *dob, char *nat, char* gender){
    Passenger *p = createPassenger();
 
    setPassengerDocumentNumber(p, doc);
    setPassengerFirstName(p, fn);
    setPassengerLastName(p, ln);
    setPassengerDob(p, dob);
    setPassengerNationality(p, nat);
    setPassengerGender(p, gender);

    g_hash_table_insert(m->passengers, strdup(doc), p);
}

int existsPassengers(PassengersManager *p, char *documentNumber){
    return g_hash_table_lookup(p->passengers, documentNumber) != NULL;
}

void destroyPassengersManager(PassengersManager *p) {
    g_hash_table_destroy(p->passengers);
    g_hash_table_destroy(p->nationalities);
    g_hash_table_destroy(p->weeks);
    free(p);
}

char* getPassengerManagerFirstName(PassengersManager* m, char *doc) {
    if (!m || !doc) return NULL;

    Passenger *p = g_hash_table_lookup(m->passengers, doc);
    if (!p) return NULL;

    return getPassengerFirstName(p);
}

char* getPassengerManagerLastName(PassengersManager* m, char *doc) {
    if (!m || !doc) return NULL;

    Passenger *p = g_hash_table_lookup(m->passengers, doc);
    if (!p) return NULL;

    return getPassengerLastName(p);
}

char* getPassengerManagerDob(PassengersManager* m, char *doc) {
    if (!m || !doc) return NULL;

    Passenger *p = g_hash_table_lookup(m->passengers, doc);
    if (!p) return NULL;

    return getPassengerDob(p);
}

char* getPassengerManagerNationality(PassengersManager* m, char *doc) {
    if (!m || !doc) return NULL;

    Passenger *p = g_hash_table_lookup(m->passengers, doc);
    if (!p) return NULL;

    return getPassengerNationality(p);
}



// -----------------------------------------------------------------



NationalityData *createNationalityData() {
    NationalityData *n = malloc(sizeof(NationalityData));

    n->airportsAndCountData = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        g_free
    );

    return n;
}

NationalityData *getOrCreateNationality(PassengersManager *p, char *nationality) {
    NationalityData *data = g_hash_table_lookup(p->nationalities, nationality);

    if (!data) {
        data = createNationalityData();
        g_hash_table_insert(
            p->nationalities,
            g_strdup(nationality),
            data
        );
    }

    return data;
}

void addAirportToNationality(PassengersManager *p, char *nationality, char *airportCode) {

    NationalityData *data = getOrCreateNationality(p, nationality);

    int *count = g_hash_table_lookup(data->airportsAndCountData, airportCode);
    if (!count) {
        int *newCount = malloc(sizeof(int));
        *newCount = 1;
        g_hash_table_insert(data->airportsAndCountData, g_strdup(airportCode), newCount);
    } else {
        (*count)++;
    }
}

void mostCommonAirport(PassengersManager *p, const char *nationality, char ***codes, int **counts, int *n){

    NationalityData *data = g_hash_table_lookup(p->nationalities, nationality);

    if (!data) {
        *codes = NULL;
        *counts = NULL;
        *n = 0;
        return;
    }

    int size = g_hash_table_size(data->airportsAndCountData);
    *codes = malloc(sizeof(char*) * size);
    *counts = malloc(sizeof(int) * size);
    *n = size;

    GHashTableIter iter;
    gpointer key, value;
    int i = 0;

    g_hash_table_iter_init(&iter, data->airportsAndCountData);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        (*codes)[i] = strdup((char*)key);
        (*counts)[i] = *(int*)value;
        i++;
    }
}




// -----------------------------------------------------------------




gint comparePassenger(gconstpointer a, gconstpointer b) {
    const PassengerWeekTotal *p1 = a;
    const PassengerWeekTotal *p2 = b;

    if (p1->totalSpent < p2->totalSpent) return 1;
    if (p1->totalSpent > p2->totalSpent) return -1;

    // empate → menor document number
    return strcmp(p1->documentNumber, p2->documentNumber);
}

void setTop10(PassengersManager *pm,  char *documentNumber, double price,  Date* departure){
    int weekId = getWeekId(departure);

    WeekTop10 *week = g_hash_table_lookup(pm->weeks, GINT_TO_POINTER(weekId));

    if (!week) {
        week = malloc(sizeof(WeekTop10));
        week->top10 = g_array_new(FALSE, FALSE, sizeof(PassengerWeekTotal));
        g_hash_table_insert(pm->weeks, GINT_TO_POINTER(weekId), week);
    }

    for (guint i = 0; i < week->top10->len; i++) {
        PassengerWeekTotal *p = &g_array_index(week->top10, PassengerWeekTotal, i);

        if (strcmp(p->documentNumber, documentNumber) == 0) {
            p->totalSpent += price;
            g_array_sort(week->top10, comparePassenger);
            return;
        }
    }

    PassengerWeekTotal newP;
    newP.documentNumber = g_strdup(documentNumber);
    newP.totalSpent = price;

    g_array_append_val(week->top10, newP);
    g_array_sort(week->top10, comparePassenger);

    if (week->top10->len > 10) {
        PassengerWeekTotal *last =
            &g_array_index(week->top10,
                           PassengerWeekTotal, 10);
        g_free(last->documentNumber);
        g_array_remove_index(week->top10, 10);
    }
}

void getTop10(PassengersManager *pm, Date* current, char **top10){
    int weekId = getWeekId(current);

    WeekTop10 *week =
        g_hash_table_lookup(pm->weeks, GINT_TO_POINTER(weekId));

    for (int i = 0; i < 10; i++)
        top10[i] = NULL;

    if (!week)
        return;

    for (guint i = 0; i < week->top10->len && i < 10; i++) {
        PassengerWeekTotal *p =
            &g_array_index(week->top10,
                           PassengerWeekTotal, i);

        top10[i] =p->documentNumber;
    }
}

Date* get_earliest_passenger_week(PassengersManager* passengers) {
    if (!passengers || !passengers->weeks) return NULL;
    
    if (g_hash_table_size(passengers->weeks) == 0) return NULL;
    
    int minWeekId = INT_MAX;
    
    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, passengers->weeks);
    
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        int weekId = GPOINTER_TO_INT(key);
        if (weekId < minWeekId) {
            minWeekId = weekId;
        }
    }
    
    if (minWeekId == INT_MAX) return NULL;
    
    return getDateFromWeekId(minWeekId);
}

Date* get_latest_passenger_week(PassengersManager* passengers) {
    if (!passengers || !passengers->weeks) return NULL;
    
    if (g_hash_table_size(passengers->weeks) == 0) return NULL;
    
    int maxWeekId = INT_MIN;
    
    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, passengers->weeks);
    
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        int weekId = GPOINTER_TO_INT(key);
        if (weekId > maxWeekId) {
            maxWeekId = weekId;
        }
    }
    
    if (maxWeekId == INT_MIN) return NULL;
    
    return getDateFromWeekId(maxWeekId);
}