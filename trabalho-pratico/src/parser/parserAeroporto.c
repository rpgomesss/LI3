#include "../../include/gestores/gestorAeroportos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

char *tiraAspas(char *str) {
    size_t len = strlen(str);

    if (len > 0 && str[0] == '"') {
        // move tudo uma posição para a esquerda
        memmove(str, str + 1, len);
        len--;
    }
    if (len > 0 && str[len - 1] == '"') {
        str[len - 1] = '\0';
    }
    return str;
}

char *proximoCampoSeguro(char **contexto) {
    char *campo = strtok_r(NULL, ",", contexto);
    if (!campo) return NULL;

    // Se o campo começa com aspas mas não termina, junta até fechar
    if (campo[0] == '"' && campo[strlen(campo) - 1] != '"') {
        char buffer[512] = "";
        strcat(buffer, campo);

        while ((campo = strtok_r(NULL, ",", contexto))) {
            strcat(buffer, ",");
            strcat(buffer, campo);
            if (campo[strlen(campo) - 1] == '"') break;
        }

        return strdup(tiraAspas(buffer));
    }

    return strdup(tiraAspas(campo));
}

int validaTipoAeroporto(const char *type){
    const char *tiposValidos[] = {
        "small_airport",
        "medium_airport",
        "large_airport",
        "heliport",
        "seaplane_base"
    };    
    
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
    char *contexto = NULL;

    char *token = strtok_r(dup, ",", &contexto);
    if (!token) { free(dup); return; }

    char *code = strdup(tiraAspas(token));
    char *name = proximoCampoSeguro(&contexto);
    char *city = proximoCampoSeguro(&contexto);
    char *country = proximoCampoSeguro(&contexto);
    char *latitudeStr = proximoCampoSeguro(&contexto);
    char *longitudeStr = proximoCampoSeguro(&contexto);
    char *icao = proximoCampoSeguro(&contexto);
    char *type = proximoCampoSeguro(&contexto);

    double latitude = atof(latitudeStr);
    double longitude = atof(longitudeStr);

    // ---- Validações ----
    int valido = 1;

    if (!validaCode(code)) valido = 0;
    if (!validaTipoAeroporto(type)) valido = 0;
    if (!validaLatitudeLongitude(latitudeStr, latitude, longitudeStr, longitude)) valido = 0;

    // ---- Se inválido, guardar no ficheiro de erros ----
    if (!valido) {
        FILE *err = fopen("resultados/airports_errors.csv", "a");
        if (err) {
            fprintf(err, "%s\n", linha);
            fclose(err);
        } else {
            perror("Erro ao abrir airports_errors.csv");
        }
    } else {
        // ---- Inserir na hash table ----
        insertHashTable_Aeroporto(t, code, name, city, country, latitude, longitude, icao, type);
    }

    // Libertar memória auxiliar
    free(code);
    free(name);
    free(city);
    free(country);
    free(latitudeStr);
    free(longitudeStr);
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
