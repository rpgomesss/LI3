#include <stdio.h>
#include "parser.h"
#include "queries.h"

int main(int argc, char** argv) {

  if (argc == 3) {
    printf("\nMain Program\n");

    char* dataset_path = argv[1];
    char* queries_file = argv[2];
    //parser(dataset_path);
    queries(queries_file);

  } else if (argc == 4) {
    printf("\nTests\n");

    //tests(argv);

  } else {
    printf("Invalid number of arguments\n");
    return 1;
  }

  return 0;
} 