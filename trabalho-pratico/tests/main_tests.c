/* #define _POSIX_C_SOURCE 200809L
#include <time.h>
#include <stdio.h>
#include <stdio.h>
#include <sys/resource.h>
#include "managers/aircraftsManager.h"
#include "managers/airportsManager.h"
#include "managers/flightsManager.h"
#include "managers/passengersManager.h"
#include "parser.h"
#include "tests.h"


#define BUFFER_SIZE 1024
#define NUM_Q1 40
#define NUM_Q2 40
#define NUM_Q3 40

typedef struct {
    int queryNum;
    int line;
    char file[128];
} Discrepancy;

void getMemoryUsage() {
    struct rusage r_usage;
    getrusage(RUSAGE_SELF, &r_usage);
    printf("Memória utilizada: %ld KB (%.2f MB)\n",
           r_usage.ru_maxrss, r_usage.ru_maxrss / 1024.0);
}


int cmpFiles(const char *expected, const char *obtained, int queryNum, Discrepancy *diffs, int *numDiffs) {
    FILE *exp = fopen(expected, "r");
    FILE *obt = fopen(obtained, "r");
    if (!exp || !obt) {
        if (exp) fclose(exp);
        if (obt) fclose(obt);
        return -1;
    }

    char l1[BUFFER_SIZE], l2[BUFFER_SIZE];
    int line = 1;
    int diff = 0;

    while (1) {
        char *res1 = fgets(l1, sizeof(l1), exp);
        char *res2 = fgets(l2, sizeof(l2), obt);

        if (!res1 && !res2) break; 

        if (res1) l1[strcspn(l1, "\n")] = '\0';
        if (res2) l2[strcspn(l2, "\n")] = '\0';

        if (!res1 || !res2 || strcmp(l1, l2) != 0) {
            if (*numDiffs < 512) { 
                diff = 1;
                diffs[*numDiffs].queryNum = queryNum;
                diffs[*numDiffs].line = line;
                snprintf(diffs[*numDiffs].file, sizeof(diffs[*numDiffs].file), "%s", obtained);
                (*numDiffs)++;
            }
        }

        line++;
    }

    fclose(exp);
    fclose(obt);

    return diff; 
}


int testQueries(int n, int startIndex, const char *prefix, const char *label) {
    int correct = 0;
    Discrepancy diffs[512];
    int numDiffs = 0;

    for (int i = 1; i <= n; i++) {
        int idx = startIndex + i - 1;
        char expected[128], obtained[128];
        snprintf(expected, sizeof(expected), "resultados-esperados/%s%d_output.txt", prefix, idx);
        snprintf(obtained, sizeof(obtained), "resultados/%s%d_output.txt", prefix, idx);

        if (cmpFiles(expected, obtained, idx, diffs, &numDiffs) == 0)
            correct++;
    }

    printf("%s: %d de %d testes ok!\n", label, correct, n);

    
    for (int i = 0; i < numDiffs; i++) {
        printf("    Discrepância na query %d: line %d de \"%s\"\n",
               diffs[i].queryNum, diffs[i].line, diffs[i].file);
    }

    return correct;
}


int main(int argc, char** argv) {

  if (argc == 4) {
    printf("\nTests Program\n");

    FlightTable* f = createFlightTable();
    AirportsManager* arprt = createAirportsManager();
    GHashTable* arcrf = createHashTableAircrafts();
    GHashTable *passengers = createHashTablePassengers();
    double times[3] = {0.0, 0.0, 0.0};

    char* dataset_path = argv[1];
    char* queries_file = argv[2];
    parser(dataset_path, f, arprt, arcrf, passengers);
    

    struct timespec startQ, endQ;
    double tTotal;    
    clock_gettime(CLOCK_REALTIME, &startQ);
    queriesTime(times, queries_file, f, arprt, arcrf);
    clock_gettime(CLOCK_REALTIME, &endQ);
    tTotal = (endQ.tv_sec - startQ.tv_sec) + (endQ.tv_nsec - startQ.tv_nsec) / 1e9;


    testQueries(NUM_Q1, 1, "command", "Q1");
    testQueries(NUM_Q2, 41, "command", "Q2");
    testQueries(NUM_Q3, 81, "command", "Q3");

    getMemoryUsage();

    printf("Tempos de execução:\n");
    printf("    Q1: %.3f s\n", times[0]);
    printf("    Q2: %.3f s\n", times[1]);
    printf("    Q3: %.3f s\n", times[2]);
    printf("Tempo total: %.3f s\n", tTotal);

    destroyFlightTable(f);
    destroyHashTableAircrafts(arcrf);
    destroyAirportsManager(arprt);
    destroyHashTablePassengers(passengers);

  } else {
    printf("Invalid number of arguments\n");
    return 1;
  }

  return 0;
} 


 */

 int main(){
    return 0;
 }