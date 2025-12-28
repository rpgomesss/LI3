#include <glib.h>
#include "queries.h"

char* query1 (char* code, AirportsManager *t) { 
    return searchAirport(t,code);
}