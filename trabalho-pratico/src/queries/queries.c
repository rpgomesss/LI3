#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "queries.h"

#define MAX_LINE 100
#define MAX_ARGS 3

void processOutput(char *output, int lineNum, int deveLiberar) {
    char filePath[100];
    snprintf(filePath, sizeof(filePath), "%s/command%d_output.txt", "resultados", lineNum);

    FILE *fp = fopen(filePath, "w");
    if (!fp) {
        printf("Erro ao criar o ficheiro '%s'\n", filePath);
        if (deveLiberar && output) free(output);
        return;
    }

    if (output && strlen(output) > 0)
        fprintf(fp, "%s", output);
    else
        fprintf(fp, "\n");

    fclose(fp);

    if (deveLiberar && output) free(output);  
}


void processQueryLine(char *line, int lineNum, FlightTable* f, GHashTable* arprt, GHashTable* arnvs) {
    if (!line || strlen(line) == 0) return;
    char *tokens[MAX_ARGS];
    int count = 0;
    char *token = strtok(line, " ");

    while (token && count < MAX_ARGS) {
        tokens[count++] = token;
        token = strtok(NULL, " ");
    }

    if (count == 0) return;
    int queryNum = atoi(tokens[0]);

    switch (queryNum) {
        case 1:
            if (count != 2) {
                fprintf(stderr, "Linha %d: query 1 inválida (esperado: '1 <code>')\n", lineNum);
                return;
            }
            processOutput(query1(tokens[1], arprt), lineNum,1);
            break;

        case 2:
            if (count == 2) processOutput(query2(tokens[1], NULL, f, arnvs), lineNum,0);
            else if (count == 3) processOutput(query2(tokens[1], tokens[2], f, arnvs), lineNum,0);
            else fprintf(stderr, "Linha %d: query 2 inválida (esperado: '2 <N> [manufacturer]')\n", lineNum);
            break;

        case 3:
            if (count != 3) {
                fprintf(stderr, "Linha %d: query 3 inválida (esperado: '3 <data_inicial> <data_final>')\n", lineNum);
                return;
            }
            processOutput(query3(tokens[1], tokens[2], f, arprt), lineNum,0);
            break;

        default:
            fprintf(stderr, "Linha %d: número de query desconhecido (%d)\n", lineNum, queryNum);
            break;
    }
}

void queries(char *file, FlightTable* f, GHashTable* arprt, GHashTable* arnvs) {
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
        processQueryLine(line, lineNum, f, arprt, arnvs);
    }

    fclose(fp);
}
