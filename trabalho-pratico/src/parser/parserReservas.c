#include "../../include/parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <glib.h>

int verificaP(char *flightsIds){
    int len = strlen(flightsIds);
    if(flightsIds[0] != '[' || flightsIds[len-1] != ']') return 0;
    return 1;
}

char *tiraP(char *str) {
    size_t len = strlen(str);

    if (len > 0 && str[0] == '[') {
        // move tudo uma posição para a esquerda
        memmove(str, str + 1, len);
        len--;
    }
    if (len > 0 && str[len - 1] == ']') {
        str[len - 1] = '\0';
    }
    return str;
}

int verificaFlightId(const char *id) {
    if (strlen(id) != 9) return 0;
    if (!isupper(id[1]) || !isupper(id[2])) return 0;
    for (int i = 3; i < 8; i++)
        if (!isdigit(id[i])) return 0;
    return 1;
}

int verificaFlightsIds(char *flightsIds) {

if (strchr(flightsIds, ',') == NULL) return verificaFlightId(flightsIds);

    char *dup = strdup(flightsIds);
    char *contexto = NULL;

    char *token = strtok_r(dup, ",", &contexto);
    if (!token) { free(dup); return 0; }
    

    while(token){

/*         while (*token == "'") token++;
        char *end = token + strlen(token) - 1;
        while (end > token && *end == "'") {
            *end = '\0';
            end--;
        } */
    
        if(verificaFlightId(token)){
            token = strtok_r(NULL, ",", &contexto);
        }
        else {
            free(dup);
            return 0;
        }
        if(token!=NULL)
        token ++;
    }    

    free(dup);
    return 1;
}

int verificaReservationId(const char *reservationId){
    int i, len = strlen(reservationId);
    if(len > 10) return  0;
    if(reservationId[0] != 'R') return 0;
    for(i=1; i<len ;i++){
        if(!isdigit(reservationId[i])) return 0;
    }
    return 1;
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

    if(verificaP(flightsIds)){
            if (!verificaFlightsIds(tiraP(flightsIds))) valido = 0;
    }
    else valido = 0;

    if (!verificaReservationId(reservationId)) valido = 0;
    if (!verificaDocumentNumber(documentNumber)) valido = 0;

    if (!valido) addErrorsFile("reservations_errors.csv",linha);

    free(reservationId);
    free(flightsIds);
    free(documentNumber);
    free(seat);
    free(price);
    free(extraLuggage);
    free(priorityBoarding);
    free(qrCode);
    free(dup);
}

void lerCSV_Reservations(const char *ficheiro) {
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
        parserReservas(linha);
    }

    free(linha);
    fclose(f);
}