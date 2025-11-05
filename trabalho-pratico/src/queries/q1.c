#include <glib.h>
#include "queries.h"
#include "include/gestores/gestorAeroportos.h"

char* query1 (GHashTable *t, char* code) { 
    return procuraHashTable_Aeroporto(t,code);
}