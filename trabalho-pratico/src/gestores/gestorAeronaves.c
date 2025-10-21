#include "../../include/gestores/gestorAeronaves.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

GHashTable* ler_csv_aeronaves(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Erro ao abrir o ficheiro: %s\n", filename);
        return NULL;
    }
    
    //cria a hash table
    GHashTable *aeronaves = g_hash_table_new_full(
        g_direct_hash,
        g_direct_equal,     
        NULL,
        destroyAeronave     
    );
    
    char *linha = NULL;
    size_t tamanho = 0;
    ssize_t lidos;

    //linha do cabecaloh
    getline(&linha, &tamanho, f);

    while((lidos = getline(&linha, &tamanho, f)) != -1) {
        linha[strcspn(linha, "\n")] = 0;

        Aeronave *a = createAeronave();

        char *divide = strtok(linha,',');
        setIdentifier(a,atoi(divide));

        divide = strtok(NULL,',');
        setManufactuer(a,divide);

        divide = strtok(NULL,',');
        setModel(a,divide);

        divide = strtok(NULL,',');
        setYear(a,atoi(divide));

        divide = strtok(NULL,',');
        setCapacity(a,atoi(divide));

        divide = strtok(NULL,',');
        setRange(a,atoi(divide));

        g_hash_table_insert(aeronaves, GINT_TO_POINTER(getIdentifier(a)), a);
    }

    free(linha);
    fclose(f);

    return aeronaves;
}