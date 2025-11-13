#include "../../include/parser.h"
#include "../../include/gestores/gestorAeronaves.h"

#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

// avança para o próximo campo do ficheiro CSV (até à vírgula)
char *proximoCampo(char **saveptr) {
    char *atual = strtok_r(NULL, ",", saveptr);
    if (!atual) return NULL;
    return strdup(tiraAspas(atual));
}

int verificaAno(char *ano) {
    int tamanho = strlen(ano);
    if (tamanho != 4 ) return 0;
    for (int i = 0; i < tamanho; i++) {
        if (ano[i] < '0' || ano[i] > '9') return 0;
    }
    if (atoi(ano) > 2025) return 0;
    return 1;
}

void parserAeronaves(GHashTable *t, const char *linha) {
    int verifica = 1;
    char *dup = strdup(linha);
    char *saveptr = NULL;

    char *atual = strtok_r(dup, ",", &saveptr);
    if (!atual) {
        free(dup);
        return;
    }

    char *identifier = strdup(tiraAspas(atual));
    char *manufacturer = proximoCampo(&saveptr);
    char *model = proximoCampo(&saveptr);

    atual = strtok_r(NULL, ",", &saveptr);
    if (!verificaAno(tiraAspas(atual))) verifica = 0;
    int year = 0;
    if (atual != NULL) {
        year = atoi(tiraAspas(atual));
    }

    atual = strtok_r(NULL, ",", &saveptr);
    int capacity = 0;
    if (atual != NULL) {
        capacity = atoi(tiraAspas(atual));
    }

    atual = strtok_r(NULL, ",", &saveptr);
    int range = 0;
    if (atual != NULL) {
        range = atoi(tiraAspas(atual));
    }

    if (verifica){
        insertHashTable(t, identifier, manufacturer, model, year, capacity, range);

        free(identifier);
        free(manufacturer);
        free(model);
        free(dup);
    }
    else{
        addErrorsFile("aircrafts_errors.csv", linha);

        free(identifier);
        free(manufacturer);
        free(model);
        free(dup);
    }
}

void lerCSV_Aeronaves(GHashTable *t, const char *ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        perror("Erro ao abrir ficheiro");
        return;
    }

    char *linha = NULL;
    size_t len = 0;

    getline(&linha, &len, f); // ignora cabeçalho

    while (getline(&linha, &len, f) != -1) {
        linha[strcspn(linha, "\n")] = '\0';
        parserAeronaves(t, linha);
    }

    free(linha);
    fclose(f);
}