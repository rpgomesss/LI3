#include <stdio.h>
#include "catalog.h"
#include "io.h"

int main(int argc, char** argv) {

  Catalog* catalog = createCatalog();
  char* dataset_path = argv[1];
  char* queries_file = argv[2];
  loadDataset(catalog, dataset_path);
  executeQueries(queries_file, catalog);

  return 0;
} 