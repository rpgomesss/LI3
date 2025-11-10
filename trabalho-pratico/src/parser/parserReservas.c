/* #include "../../include/parser.h"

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

char *tiraParenteses(char *s){
    size_t len = strlen(s);
    if (s[0] == '[' && s[len - 1] == ']') {
        s[len - 1] = '\0';
        s++;
    }
    len--;
    if (s[0] == "'" && s[len - 1] == "'") {
        s[len - 1] = '\0';
        s++;
    }
    return s;
}

int verificaFlightID(const char *id) {
    if (strlen(id) != 7) return 0;
    if (!isupper(id[0]) || !isupper(id[1])) return 0;
    for (int i = 2; i < 7; i++)
        if (!isdigit(id[i])) return 0;
    return 1;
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

void parserReservas(const char *linha) {
    char *dup = strdup(linha);
    char *contexto = NULL;

    char *token = strtok_r(dup, ",", &contexto);
    if (!token) { free(dup); return; }

    char *reservationId = strdup(tiraAspas(token));
    char *flightsIds = proximoCampoSeguro(&contexto);
    char *documentNumber = proximoCampoSeguro(&contexto);
    char *seat = proximoCampoSeguro(&contexto);
    char *price = proximoCampoSeguro(&contexto);
    char *extraLuggage = proximoCampoSeguro(&contexto);
    char *priorityBoarding = proximoCampoSeguro(&contexto);
    char *qrCode = proximoCampoSeguro(&contexto);

    int valido = 1;

    if (!verificaEmail(email)) valido = 0;
    if (!verificaDocumentNumber(documentNumber)) valido = 0;
    if (!verificaGender(gender)) valido = 0;

    if (!valido) //errorsFile(ficheiro,linha);

    free(documentNumber);
    free(firstName);
    free(lastName);
    free(dob);
    free(nationality);
    free(gender);
    free(email);
    free(phone);
    free(address);
    free(photo);
}

void lerCSV_Passageiros(const char *ficheiro) {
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
        parserPassageiros(linha);
    }

    free(linha);
    fclose(f);
} */