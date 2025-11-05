#include <stdio.h>
#include <glib.h>
#include "gestores/gestorAeronaves.h"
#include "gestores/gestorAeroportos.h"
#include "gestores/gestorVoos.h"
#include "parser.h"
#include "queries.h"

int main(int argc, char** argv) {

  if (argc == 3) {
    printf("\nMain Program\n");

    FlightTable* f = createFlightTable();
    GHashTable* arprt = createHashTable_Aeroporto();
    GHashTable* arnvs = createHashTable();

    char* dataset_path = argv[1];
    char* queries_file = argv[2];
    parser(dataset_path, f, arprt, arnvs);
    queries(queries_file, f, arprt, arnvs);

    destroyFlightTable(f);
    destroyHashTableAeronaves(arnvs);
    destroyHashTable_Aeroporto(arprt);

  } else {
    printf("Invalid number of arguments\n");
    return 1;
  }

  return 0;
} 