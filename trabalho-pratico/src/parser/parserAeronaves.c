#include "../../include/parser.h"
#include "../../include/gestores/gestorAeronaves.h"

#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

//tira as aspas no inicio e no fim de cada palavra
char *tiraAspas(char *s) {
    size_t len = strlen(s);
    if (s[0] == '"' && s[len - 1] == '"') {
        s[len - 1] = '\0';
        s++;
    }
    return s;
}

//avanca para o proximo campo do ficheiro csv (ate à virgula)
char *proximoCampo() {
    char *atual = strtok(NULL, ",");
    if (!atual) return NULL;
    return strdup(tiraAspas(atual));
}

int verificaAno(char *ano){
    int tamanho = strlen(ano);
    if (tamanho > 4) return 0;
    else if(atoi(ano) > 2025) return 0;
    for(int i=0; i < tamanho; i++){
        if(ano[i]<'0' || ano[i]>'9') return 0;
    }
    return 1;
}

void parserAeronaves(GHashTable *t, const char *linha) {
    int verifica = 1;
    char *dup = strdup(linha);
    char *atual = strtok(dup, ",");
    if (!atual){
        free(dup);
        return;
    }
    
    char *identifier = strdup(tiraAspas(atual));

    char *manufacturer = proximoCampo();

    char *model = proximoCampo();

    atual = strtok(NULL, ",");
    if(!verificaAno(atual)) verifica = 0;
    int year = 0;
    if (atual != NULL) {
        year = atoi(tiraAspas(atual));
    }
    
    atual = strtok(NULL, ",");
    int capacity = 0;
    if (atual != NULL) {
        capacity = atoi(tiraAspas(atual));
    }
    
    atual = strtok(NULL, ",");
    int range = 0;
    if (atual != NULL) {
        range = atoi(tiraAspas(atual));
    }
    
    if(verifica) insertHashTable(t, identifier, manufacturer, model, year, capacity, range);
    else ;// addErrorsFile (aircrafts_errors.csv, linha);

    free(identifier);
    free(manufacturer);
    free(model);
    free(dup);
}

void lerCSV_Aeronaves(GHashTable *t, const char *ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        perror("Erro ao abrir ficheiro");
        return;
    }

    char *linha = NULL;
    size_t len = 0;

    getline(&linha, &len, f);

    while (getline(&linha, &len, f) != -1) {
        linha[strcspn(linha, "\n")] = '\0';
        parserAeronaves(t, linha);
    }

    free(linha);
    fclose(f);
}

int main() {
    // Criar a hash table (gestor)
    GHashTable *aeronaves = createHashTable();

    // Ler ficheiro CSV
    const char *ficheiro = "../dataset-fase-1/sem_erros/aircrafts.csv";
    printf("A ler ficheiro: %s\n", ficheiro);
    lerCSV_Aeronaves(aeronaves, ficheiro);

    // Pedir identificador ao utilizador
    char id[50];
    printf("\nDigite o identificador da aeronave a procurar: ");
    scanf("%49s", id);

    // Procurar na hash table
    Aeronave *a = procuraHashTableAeronaves(aeronaves, id);

    char *ide = getIdentifier(a);
    char *man = getManufacturer(a);
    char *mod = getModel(a);


    if (a) {
        printf("\n Aeronave encontrada:\n");
        printf("ID: %s\n", id);
        printf("Fabricante: %s\n", man);
        printf("Modelo: %s\n", mod);
        printf("Ano: %d\n", getYear(a));
        printf("Capacidade: %d\n", getCapacity(a));
        printf("Alcance: %d\n", getRange(a));
    } else {
        printf("\n Nenhuma aeronave encontrada com ID %s\n", id);
    }

    // Libertar memória
    free(ide);
    free(man);
    free(mod);
    destroyHashTableAeronaves(aeronaves);

    return 0;
}