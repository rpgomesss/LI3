#include <stdio.h>
#include "catalog.h"
#include "io.h"

void initializeQueries(Catalog* catalog) {
    if (!catalog) return;

    int queryNum;
    while (1) {
        printf("\nQue query deseja executar? (1-6, 0 para sair): ");
        if (scanf("%d", &queryNum) != 1) { printf("Entrada inválida.\n"); return; }
        if (queryNum == 0) { printf("A sair do programa interativo.\n"); break; }

        char *args[3];
        int argc = 0;
        char separator = ';';
        getchar();

        switch (queryNum) {

            case 1: {
                char airport[32];
                printf("Código do aeroporto: ");
                scanf("%s", airport);

                args[0] = airport;
                argc = 1;
                break;
            }

            case 2: {
                char n[16], manufacturer[64];
                printf("N: ");
                scanf("%s", n);             
                printf("Fabricante (ou ENTER para nenhum): ");
                getchar();
                fgets(manufacturer, sizeof(manufacturer), stdin);
                manufacturer[strcspn(manufacturer, "\n")] = '\0';

                args[0] = n;
                argc = 1;
                if (strlen(manufacturer) > 0) {
                    args[1] = manufacturer;
                    argc = 2;
                }
                break;
            }

            case 3: {
                char begin[16], end[16];
                printf("Data inicial (YYYY-MM-DD): ");
                scanf("%s", begin);
                printf("Data final (YYYY-MM-DD): ");
                scanf("%s", end);

                args[0] = begin;
                args[1] = end;
                argc = 2;
                break;
            }

            case 4: {
                char begin[16], end[16];
                printf("Data inicial (YYYY-MM-DD): ");
                scanf("%s", begin);
                printf("Data final (YYYY-MM-DD): ");
                scanf("%s", end);

                args[0] = begin;
                args[1] = end;
                argc = 2;
                break;
            }

            case 5: {
                char n[16];
                printf("N: ");
                scanf("%s", n);

                args[0] = n;
                printf("%s args\n", args[0]);
                argc = 1;
                break;
            }

            case 6: {
                char country[64];
                printf("País: ");
                scanf("%s", country);

                args[0] = country;
                argc = 1;
                break;
            }

            default:
                printf("Query inválida.\n");
                continue;
        }

        executeQuery(
            queryNum,
            args,
            argc,
            0,          
            catalog,
            separator
        );
    }
}

int main() {

  Catalog* catalog = createCatalog();
  
  char* dataset_path[256];
  printf("\nIntroduza o caminho dos ficheiros de dados: ");
  scanf("%s", dataset_path);
  printf("A carregar o dataset...\n");
  loadDataset(catalog, dataset_path);
  printf("Dataset carregado!\n");

  initializeQueries(catalog);
  destroyCatalog(catalog);

  return 0;
} 