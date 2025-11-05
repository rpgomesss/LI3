#include <glib.h>
#include "queries.h"
#include "gestores/gestorAeroportos.h"

char* query1 (char* code, GHashTable *t) { 
    return procuraHashTable_Aeroporto(t,code);
}