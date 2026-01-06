/* #define _POSIX_C_SOURCE 200809L
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "queries.h"
#include "tests.h"

#define MAX_LINE 100
#define MAX_ARGS 3


void processQueryLineTimes(double *times, char *line, int lineNum, FlightTable* f, AirportsManager* arprt, GHashTable* arcrf) {
    if (!line || strlen(line) == 0) return;
    char *tokens[MAX_ARGS];
    int count = 0;
    
    char *saveptr = NULL;
    char *token = strtok_r(line, " ", &saveptr);

    while (token && count < MAX_ARGS) {
        tokens[count++] = token;
        token = strtok_r(NULL, " ", &saveptr);
    }


    if (count == 0) return;
    int queryNum = atoi(tokens[0]);

    struct timespec start, end;
    double elapsed = 0.0;

    switch (queryNum) {
        case 1:
            clock_gettime(CLOCK_REALTIME, &start);
            if (count != 2) {
                fprintf(stderr, "Linha %d: query 1 inválida (esperado: '1 <code>')\n", lineNum);
                return;
            }
            processOutput(query1(tokens[1], arprt), lineNum);
            clock_gettime(CLOCK_REALTIME, &end);
            elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec)/1e9;
            times[0] += elapsed;
            break;

        case 2:
            clock_gettime(CLOCK_REALTIME, &start);
            if (count == 2) processOutput(query2(tokens[1], NULL, f, arcrf), lineNum);
            else if (count == 3) processOutput(query2(tokens[1], tokens[2], f, arcrf), lineNum);
            else fprintf(stderr, "Linha %d: query 2 inválida (esperado: '2 <N> [manufacturer]')\n", lineNum);
            clock_gettime(CLOCK_REALTIME, &end);
            elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec)/1e9;
            times[1] += elapsed;
            break;

        case 3:
            clock_gettime(CLOCK_REALTIME, &start);
            if (count != 3) {
                fprintf(stderr, "Linha %d: query 3 inválida (esperado: '3 <data_inicial> <data_final>')\n", lineNum);
                return;
            }
            processOutput(query3(tokens[1], tokens[2], f, arprt), lineNum);
            clock_gettime(CLOCK_REALTIME, &end);
            elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec)/1e9;
            times[2] += elapsed;
            break;

        default:
            fprintf(stderr, "Linha %d: número de query desconhecido (%d)\n", lineNum, queryNum);
            break;
    }
}

void queriesTime(double *times, char *file, FlightTable* f, AirportsManager* arprt, GHashTable* arcrf) {
    if (!file) {
        fprintf(stderr, "Erro: nome do ficheiro é NULL.\n");
        return;
    }
    FILE *fp = fopen(file, "r");
    if (!fp) {
        fprintf(stderr, "Erro: não foi possível abrir o ficheiro '%s'\n", file);
        return;
    }

    char line[MAX_LINE];
    int lineNum = 0;

    while (fgets(line, sizeof(line), fp)) {
        lineNum++;
        line[strcspn(line, "\n")] = '\0';
        if (strspn(line, " \t\r") == strlen(line)) continue;
        processQueryLineTimes(times, line, lineNum, f, arprt, arcrf);
    }

    fclose(fp);
}
 */