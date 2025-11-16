#include <glib.h>
#include "queries.h"
#include "managers/airportsManager.h"

char* query1 (char* code, GHashTable *t) { 
    return searchHashTableAirports(t,code);
}