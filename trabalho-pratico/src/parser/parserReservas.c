#include "../../include/parser.h"
#include "../../include/gestores/gestorPassageiros.h" 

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

/* int verificaFlightId(const char *id) {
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
    
        for(int i=0 ; i < 2 && token ; i++){
        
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
        if(token != NULL){
            free(dup);
            return 0;
        }
        free(dup);
        return 1;
} */

int verificaReservationId(const char *reservationId){
    int i, len = strlen(reservationId);
    if(len > 10) return  0;
    if(reservationId[0] != 'R') return 0;
    for(i=1; i<len ;i++){
        if(!isdigit(reservationId[i])) return 0;
    }
    return 1;
}

int verificaDocumentNumberReservas(char *documentNumber, GHashTable *passageiros){
    int len = strlen(documentNumber);
    if (len != 9) return 0;
    for(int i = 0 ; i < len ; i++){
        if(!isdigit(documentNumber[i])) return 0;
        if(documentNumber[i] == ' ') return 0;
    }
    if(!existePassageiro(passageiros,documentNumber)) return 0;

    return 1;
}

char *tiraPlicas(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[0] == '\'') {
        memmove(str, str + 1, len);
        len--;
    }
    if (len > 0 && str[len - 1] == '\'') {
        str[len - 1] = '\0';
    }
    return str;
}

int verificaFlightsExistemEConectam(FlightTable *voos, char *flightsIds) {
    char *ids = tiraP(flightsIds);
    char *dup = strdup(ids);
    char *contexto = NULL;
    char *token = strtok_r(dup, ",", &contexto);

    char *id1 = NULL, *id2 = NULL;
    int count = 0;

    while (token) {
        g_strstrip(token);
        tiraPlicas(token);  
        if (count == 0)
            id1 = strdup(token);
        else if (count == 1)
            id2 = strdup(token);
        else { 
            free(dup);
            free(id1);
            free(id2);
            return 0;
        }
        count++;
        token = strtok_r(NULL, ",", &contexto);
    }

    int valido = 1;
    if (count == 1) {
        if (!existeVoo(voos, id1)) valido = 0;
    } else if (count == 2) {
        if (!existeVoo(voos, id1) || !existeVoo(voos, id2) ||
            !voosConectados(voos, id1, id2)) valido = 0;
    } else valido = 0;

    free(dup);
    free(id1);
    free(id2);
    return valido;
}

void parserReservas(const char *linha, GHashTable *passageiros, FlightTable *voos) {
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

    //if(verificaP(flightsIds)){
    //        if (!verificaFlightsIds(tiraP(flightsIds))) valido = 0;
    //}
    //else valido = 0;
    //if (verificaP(flightsIds)) {
    //} else valido = 0; 

    if (!verificaFlightsExistemEConectam(voos, flightsIds)) valido = 0; 
    if (!verificaReservationId(reservationId)) valido = 0;
    if (!verificaDocumentNumberReservas(documentNumber, passageiros)) valido = 0;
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

void lerCSV_Reservations(const char *ficheiro, GHashTable *passageiros, FlightTable *voos) {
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
        parserReservas(linha, passageiros, voos);
    }

    free(linha);
    fclose(f);
}