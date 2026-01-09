#include <stdio.h>
#include "catalog.h"
#include "io.h"
#include "parser.h"
#include "utils/datetime.h"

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
                while (1){
                printf("Código do aeroporto: ");
                scanf("%s", airport);
                if(verifyCode(airport)) break;
                else printf("Código de aeroporto errado!\n");
                }
                
                args[0] = strdup(airport);
                argc = 1;
                break;
            }

            case 2: {
                char n[16], manufacturer[64];
                 while (1) {
                    printf("N: ");
                    scanf("%15s", n);
                    if (atoi(n) > 0) break;
                    else printf("N tem que ser um número positivo!\n");
                }           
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

            case 3:{
                char begin[16], end[16];
                while (1) {
                    printf("Data inicial (YYYY-MM-DD): ");
                    scanf("%15s", begin);
                    if (verifyDate(begin)) break;
                    else printf("Data inválida!\n");
                }
                while (1) {
                    printf("Data final (YYYY-MM-DD): ");
                    scanf("%15s", end);
                    if (!verifyDate(end)) { 
                        printf("Data inválida!\n"); 
                        continue; 
                    }
                    if (previousDate(end, begin)) { 
                        printf("Data final deve ser igual ou posterior à data inicial!\n"); 
                        continue; 
                    }
                    break;
                }
                args[0] = strdup(begin);
                args[1] = strdup(end);
                argc = 2;
                break;
            }

            case 4: {
                char begin[16], end[16];
                argc = 0;   


                while (1) {
                    printf("Data inicial (YYYY-MM-DD) ou ENTER para ignorar: ");
                    fgets(begin, sizeof(begin), stdin);
                
                    
                    if (begin[0] == '\n') {
                        argc = 0;
                        break;
                    }
                
                    begin[strcspn(begin, "\n")] = '\0';
                
                    if (!verifyDate(begin)) {
                        printf("Data inválida!\n");
                        continue;   
                    }
                
    
                    while (1) {
                        printf("Data final (YYYY-MM-DD): ");
                        fgets(end, sizeof(end), stdin);
                        end[strcspn(end, "\n")] = '\0';
                    
                        if (!verifyDate(end)) {
                            printf("Data inválida!\n");
                            continue;
                        }
                    
                        if (previousDate(end, begin)) {
                            printf("Data final deve ser igual ou posterior à data inicial!\n");
                            continue;
                        }
                    
                        break;
                    }
                
                    args[0] = strdup(begin);
                    args[1] = strdup(end);
                    argc = 2;
                    break;
                }
            
                break;
            }
        
            case 5: {
                char n[16];
                while (1) {
                    printf("N: ");
                    scanf("%15s", n);
                    if (atoi(n) > 0) break;
                    else printf("N tem que ser um número positivo!\n");
                }

                args[0] = strdup(n);
                printf("%s args\n", args[0]);
                argc = 1;
                break;
            }

            case 6: {
                char country[64];
                printf("País: ");
                scanf("%s", country);

                args[0] = strdup(country);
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

int validateDatasetPath(const char *dataset_path) {
    if (!dataset_path) return 0;

    DIR *dir = opendir(dataset_path);
    if (!dir) {
        printf("Diretoria em falta ou inválida!\n");
        return 0;
    }
    closedir(dir);

    const char *files[] = {
        "aircrafts.csv",
        "airports.csv",
        "flights.csv",
        "passengers.csv",
        "reservations.csv"
    };

    char path[512];
    for (int i = 0; i < 5; i++) {
        snprintf(path, sizeof(path), "%s/%s", dataset_path, files[i]);
        FILE *f = fopen(path, "r");
        if (!f) {
            printf("Erro: ficheiro em falta -> %s\n", files[i]);
            return 0;
        }
        fclose(f);
    }
    return 1;
}

int main() {
    
    Catalog* catalog = createCatalog();
    char dataset_path[256];

        while (1) {
          printf("\nIntroduza o caminho dos ficheiros de dados: ");
          scanf("%255s", dataset_path);

          if (!validateDatasetPath(dataset_path))
              continue;

          break;
      }

    printf("A carregar o dataset...\n");
    loadDataset(catalog, dataset_path);
    printf("Dataset carregado!\n");

    initializeQueries(catalog);
    destroyCatalog(catalog);

    return 0;
} 