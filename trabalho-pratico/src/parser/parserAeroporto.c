#include "include/gestores/gestorAeroportos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>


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

int validaTipoAeroporto(const char *type){
    char tiposValidos[] = {"small_airport", "medium_airport","large_airport", "heliport","seaplane_base"};
    for (int i = 0; i < 5; i++){
        if (strcmp(type,tiposValidos[i]) == 0) return 1;
    }
    return 0;
}

int validaCarateres (const char *str){
    int ponto = 0, digitosAntes = 0, digitosDepois = 0;
    const char *s = str;

    if (*s == '-') s++;
    while (*s) {
        if (*s == '.') {
            if (ponto) return 0; // já tinha um ponto
            ponto = 1;
        } else if (isdigit(*s)) {
            if (ponto) digitosDepois++;
            else digitosAntes++;
        } else {
            return 0; // caracter inválido
        }
        s++;
    }
    if (digitosAntes < 1 || digitosDepois < 1 || digitosDepois > 8) return 0;
    return 1;
}

int validaLatitudeLongitude(const char *latitude, double valor_latitude, const char *longitude, double valor_longitude ){
    if ((valor_latitude < -90 || valor_latitude > 90) 
         || (valor_longitude < -180 || valor_longitude > 180)) return 0;
    
    if(!validaCarateres(latitude) || !validaCarateres(longitude)) return 0;

    return 1;
}

int validaCode (const char *code){
    if (!code || strlen(code) != 3) return 0;
    for (int i = 0; i < 3; i++) {
        if (code[i] < 'A' || code[i] > 'Z') return 0;
    }
    return 1;
}

void parserAeroportos(GHashTable *t, const char *linha) {
    char *dup = strdup(linha);
    char *atual = strtok(dup, ",");
    if (!atual) {
        free(dup);
        return;
    }

    // Campos esperados: code,name,city,country,latitude,longitude,icao,type
    char *code = strdup(tiraAspas(atual));
    char *name = proximoCampo();
    char *city = proximoCampo();
    char *country = proximoCampo();

    atual = strtok(NULL, ",");
    double latitude = 0.0;
    if (atual) latitude = atof(tiraAspas(atual));

    atual = strtok(NULL, ",");
    double longitude = 0.0;
    if (atual) longitude = atof(tiraAspas(atual));

    char *icao = proximoCampo();
    char *type = proximoCampo();

    // Inserir na hash table
    insertHashTable_Aeroporto(t, code, name, city, country, latitude, longitude, icao, type);

    // Libertar memória auxiliar
    free(code);
    free(name);
    free(city);
    free(country);
    free(icao);
    free(type);
    free(dup);
}

// ---------- Leitura do ficheiro CSV ----------
void lerCSV_Aeroportos(GHashTable *t, const char *ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        perror("Erro ao abrir ficheiro");
        return;
    }

    char *linha = NULL;
    size_t len = 0;

    // Ignorar cabeçalho
    getline(&linha, &len, f);

    // Ler linha a linha
    while (getline(&linha, &len, f) != -1) {
        linha[strcspn(linha, "\n")] = '\0'; // remover \n
        parserAeroportos(t, linha);
    }

    free(linha);
    fclose(f);
}
