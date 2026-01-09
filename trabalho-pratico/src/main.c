#include <stdio.h>
#include "catalog.h"
#include "io.h"

int main(int argc, char** argv) {
  if(argc != 3) return 1;

  Catalog* catalog = createCatalog();
  char* dataset_path = argv[1];
  char* queries_file = argv[2];
  loadDataset(catalog, dataset_path);
  executeQueries(queries_file, catalog);
  destroyCatalog(catalog);

  return 0;
} 