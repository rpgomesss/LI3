#include "managers/aircraftsManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

typedef struct aircraftCount {
    char *aircraftId;
    char *manufacturer;
    char *model;
    int flightCount;
} AircraftCount;

typedef struct aircraftsmanager {
    GHashTable *aircrafts;

    GArray     *aircraftCounts;
    GHashTable *indexById;
}AircraftsManager;

AircraftsManager *createAircraftsManager() {
    AircraftsManager *am = malloc(sizeof(AircraftsManager));

    am->aircrafts = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        free,
        destroyAircraft
    );

    am->aircraftCounts = g_array_new(FALSE, FALSE, sizeof(AircraftCount));

    am->indexById = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        free,
        free
    );

    return am;
}

void freeAircraftsManager(AircraftsManager *am) {
    for (guint i = 0; i < am->aircraftCounts->len; i++) {
        AircraftCount *ac = &g_array_index(am->aircraftCounts, AircraftCount, i);
        free(ac->aircraftId);
        free(ac->manufacturer);
        free(ac->model);
    }

    g_array_free(am->aircraftCounts, TRUE);
    g_hash_table_destroy(am->indexById);
    g_hash_table_destroy(am->aircrafts);
    free(am);
}




void addAircraft(AircraftsManager *a, char *identifier, char *manufacturer, char *model, int year){
    Aircraft *aircraft = createAircraft();
 
    setIdentifier(aircraft, identifier);
    setManufacturer(aircraft, manufacturer);
    setModel(aircraft, model);
    setYear(aircraft, year);

    g_hash_table_insert(a->aircrafts, strdup(identifier), aircraft);
}

int existsAircraft(AircraftsManager *a, char *identifier){
    return g_hash_table_lookup(a->aircrafts, identifier) != NULL;
}


char* getAircraftManagerManufacturer(AircraftsManager* m, char *id) {
    if (!m || !id) return NULL;

    Aircraft *a = g_hash_table_lookup(m->aircrafts, id);
    if (!a) return NULL;

    return getManufacturer(a);
}

char* getAircraftManagerModel(AircraftsManager* m, char *id) {
    if (!m || !id) return NULL;

    Aircraft *a = g_hash_table_lookup(m->aircrafts, id);
    if (!a) return NULL;

    return getModel(a);
}


void incrementAircraftFlight(AircraftsManager *am, char *aircraftId, 
                             char *manufacturer, char *model) {
    // Verifica se o avião já existe na hash table
    int *pIndex = g_hash_table_lookup(am->indexById, aircraftId);

    if (pIndex) {
        // Já existe: incrementa flightCount
        int index = *pIndex;
        AircraftCount *ac = &g_array_index(am->aircraftCounts, AircraftCount, index);
        ac->flightCount++;
        free(manufacturer);
        free(model);
        return;
    }

    // Não existe: cria novo AircraftCount
    AircraftCount newAC;
    newAC.aircraftId   = g_strdup(aircraftId);
    newAC.manufacturer = manufacturer;
    newAC.model        = model;
    newAC.flightCount  = 1;

    // Adiciona na GArray
    g_array_append_val(am->aircraftCounts, newAC);
    int newIndex = am->aircraftCounts->len - 1;

    // Guarda o índice como ponteiro na hash table
    int *indexPtr = malloc(sizeof(int));
    *indexPtr = newIndex;
    g_hash_table_insert(am->indexById, g_strdup(aircraftId), indexPtr);
}


gint compareAircraftCount(gconstpointer a, gconstpointer b) {
    const AircraftCount *x = a;
    const AircraftCount *y = b;

    if (y->flightCount != x->flightCount)
        return y->flightCount - x->flightCount;

    return strcmp(x->aircraftId, y->aircraftId); 
}

void sortAircraftCounts(AircraftsManager *am) {
    if (!am || !am->aircraftCounts) return;
    g_array_sort(am->aircraftCounts, compareAircraftCount);
}

int getAircraftCountSize(AircraftsManager *am) {
    return am->aircraftCounts->len;
}

AircraftCount *getAircraftCountAt(AircraftsManager *am, int index) {
    if (index < 0 || index >= (int)am->aircraftCounts->len)
        return NULL;

    return &g_array_index(am->aircraftCounts, AircraftCount, index);
}

void getAircraftCounts(AircraftsManager *am, char ***aircraftIds, char ***manufacturers, char ***models, int **counts, int *n){
    int size = am->aircraftCounts->len;

    *aircraftIds   = malloc(sizeof(char*) * size);
    *manufacturers = malloc(sizeof(char*) * size);
    *models        = malloc(sizeof(char*) * size);
    *counts        = malloc(sizeof(int) * size);

    *n = size;

    for (int i = 0; i < size; i++) {
        AircraftCount *ac = &g_array_index(am->aircraftCounts, AircraftCount, i);

        (*aircraftIds)[i]   = strdup(ac->aircraftId);
        (*manufacturers)[i] = strdup(ac->manufacturer);
        (*models)[i]        = strdup(ac->model);
        (*counts)[i]        = ac->flightCount;
    }
}