#define _POSIX_C_SOURCE 200809L
#include <time.h>
#include <stdio.h>
#include <stdio.h>
#include <sys/resource.h>
#include "gestores/gestorAeronaves.h"
#include "gestores/gestorAeroportos.h"
#include "gestores/gestorVoos.h"
#include "gestores/gestorPassageiros.h"
#include "parser.h"
#include "tests.h"


#define BUFFER_SIZE 1024
#define NUM_Q1 40
#define NUM_Q2 40
#define NUM_Q3 40

typedef struct {
    int queryNum;
    int linha;
    char ficheiro[128];
} Discrepancia;

void medirMemoria() {
    struct rusage r_usage;
    getrusage(RUSAGE_SELF, &r_usage);
    printf("Memória utilizada: %ld KB (%.2f MB)\n",
           r_usage.ru_maxrss, r_usage.ru_maxrss / 1024.0);
}


int compararFicheiros(const char *esperado, const char *obtido, int queryNum, Discrepancia *diffs, int *numDiffs) {
    FILE *esp = fopen(esperado, "r");
    FILE *obt = fopen(obtido, "r");
    if (!esp || !obt) {
        if (esp) fclose(esp);
        if (obt) fclose(obt);
        return -1;
    }

    char l1[BUFFER_SIZE], l2[BUFFER_SIZE];
    int linha = 1;
    int diff = 0;

    while (1) {
        char *res1 = fgets(l1, sizeof(l1), esp);
        char *res2 = fgets(l2, sizeof(l2), obt);

        if (!res1 && !res2) break; // fim de ambos os ficheiros

        // normalizar strings para remover \n
        if (res1) l1[strcspn(l1, "\n")] = '\0';
        if (res2) l2[strcspn(l2, "\n")] = '\0';

        if (!res1 || !res2 || strcmp(l1, l2) != 0) {
            if (*numDiffs < 512) { // limite do array
                diff = 1;
                diffs[*numDiffs].queryNum = queryNum;
                diffs[*numDiffs].linha = linha;
                snprintf(diffs[*numDiffs].ficheiro, sizeof(diffs[*numDiffs].ficheiro), "%s", obtido);
                (*numDiffs)++;
            }
        }

        linha++;
    }

    fclose(esp);
    fclose(obt);

    return diff; 
}


int testarQueries(int n, int startIndex, const char *prefixo, const char *label) {
    int corretos = 0;
    Discrepancia diffs[512];
    int numDiffs = 0;

    for (int i = 1; i <= n; i++) {
        int idx = startIndex + i - 1;
        char esperado[128], obtido[128];
        snprintf(esperado, sizeof(esperado), "resultados-esperados/%s%d_output.txt", prefixo, idx);
        snprintf(obtido, sizeof(obtido), "resultados/%s%d_output.txt", prefixo, idx);

        if (compararFicheiros(esperado, obtido, idx, diffs, &numDiffs) == 0)
            corretos++;
    }

    printf("%s: %d de %d testes ok!\n", label, corretos, n);

    // mostrar discrepâncias no fim
    for (int i = 0; i < numDiffs; i++) {
        printf("    Discrepância na query %d: linha %d de \"%s\"\n",
               diffs[i].queryNum, diffs[i].linha, diffs[i].ficheiro);
    }

    return corretos;
}


int main(int argc, char** argv) {

  if (argc == 4) {
    printf("\nTests Program\n");

    FlightTable* f = createFlightTable();
    GHashTable* arprt = createHashTable_Aeroporto();
    GHashTable* arnvs = createHashTable();
    GHashTable *passageiros = createHashTablePassageiros();
    double times[3] = {0.0, 0.0, 0.0};

    char* dataset_path = argv[1];
    char* queries_file = argv[2];
    parser(dataset_path, f, arprt, arnvs, passageiros);
    

    struct timespec startQ, endQ;
    double tTotal;    
    clock_gettime(CLOCK_REALTIME, &startQ);
    queriesTime(times, queries_file, f, arprt, arnvs);
    clock_gettime(CLOCK_REALTIME, &endQ);
    tTotal = (endQ.tv_sec - startQ.tv_sec) + (endQ.tv_nsec - startQ.tv_nsec) / 1e9;


    testarQueries(NUM_Q1, 1, "command", "Q1");
    testarQueries(NUM_Q2, 41, "command", "Q2");
    testarQueries(NUM_Q3, 81, "command", "Q3");

    medirMemoria();

    printf("Tempos de execução:\n");
    printf("    Q1: %.3f s\n", times[0]);
    printf("    Q2: %.3f s\n", times[1]);
    printf("    Q3: %.3f s\n", times[2]);
    printf("Tempo total: %.3f s\n", tTotal);

    destroyFlightTable(f);
    destroyHashTableAeronaves(arnvs);
    destroyHashTable_Aeroporto(arprt);
    destroyHashTable_Passageiros(passageiros);

  } else {
    printf("Invalid number of arguments\n");
    return 1;
  }

  return 0;
} 


