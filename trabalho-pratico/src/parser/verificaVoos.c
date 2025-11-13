#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "parser.h"

// ---- Funções auxiliares ----

// Verifica formato e validade da data ou datetime
int validaData(const char *data) {
    if (!data || strlen(data) < 10) return 0;

    int ano, mes, dia, hora = 0, min = 0;
    // Caso tenha espaço, é datetime
    if (sscanf(data, "%d-%d-%d %d:%d", &ano, &mes, &dia, &hora, &min) < 3)
        return 0;

    if (ano < 1900 || mes < 1 || mes > 12 || dia < 1 || dia > 31) return 0;
    if (hora < 0 || hora > 23 || min < 0 || min > 59) return 0;

    // Verifica se a data não é no futuro
    time_t t = time(NULL);
    struct tm atual = *localtime(&t); //errado

    if (ano > atual.tm_year + 1900) return 0;
    if (ano == atual.tm_year + 1900 && mes > atual.tm_mon + 1) return 0;
    if (ano == atual.tm_year + 1900 && mes == atual.tm_mon + 1 && dia > atual.tm_mday) return 0;

    return 1;
}

// Verifica se uma data é anterior a outra (yyyy-mm-dd hh:mm)
int dataAnterior(const char *d1, const char *d2) {
    struct tm tm1 = {0}, tm2 = {0};
    if (sscanf(d1, "%d-%d-%d %d:%d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday, &tm1.tm_hour, &tm1.tm_min) < 3) return 0;
    if (sscanf(d2, "%d-%d-%d %d:%d", &tm2.tm_year, &tm2.tm_mon, &tm2.tm_mday, &tm2.tm_hour, &tm2.tm_min) < 3) return 0;

    tm1.tm_year -= 1900;
    tm2.tm_year -= 1900;
    tm1.tm_mon -= 1;
    tm2.tm_mon -= 1;

    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);

    return difftime(t1, t2) < 0;  // d1 < d2
}

// Verifica formato do ID de voo (AA12345)
int verificaFlightId(const char *id) {
    if (strlen(id) != 7) return 0;
    if (!isupper(id[0]) || !isupper(id[1])) return 0;
    for (int i = 2; i < 7; i++)
        if (!isdigit(id[i])) return 0;
    return 1;
}

// Verifica código IATA (3 letras maiúsculas)
int verificaCodigoIATA(const char *codigo) {
    if (strlen(codigo) != 3) return 0;
    for (int i = 0; i < 3; i++)
        if (!isupper(codigo[i])) return 0;
    return 1;
}

// ---- Função principal ----

int verificaVoos(const char *id, const char *departure, const char *actualDeparture,
                 const char *arrival, const char *actualArrival, const char *origin,
                 const char *destination, const char *status) {
    int valido = 1;

    // --- Sintático ---
    if (!verificaFlightId(id)) return 0;
    if (!validaData(departure)) return 0;
    if (!validaData(arrival)) return 0;
    if (strcmp(actualDeparture, "N/A") != 0 && !validaData(actualDeparture)) return 0;
    if (strcmp(actualArrival, "N/A") != 0 && !validaData(actualArrival)) return 0;
    if (!verificaCodigoIATA(origin) || !verificaCodigoIATA(destination)) return 0;
    if (strcmp(status, "Cancelled") != 0 &&
        strcmp(status, "Delayed") != 0 &&
        strcmp(status, "On Time") != 0)
        return 0;

    // --- Lógico ---
    // Destination != origin
    if (strcmp(origin, destination) == 0) return 0;

    // Arrival >= Departure
    if (!dataAnterior(departure, arrival)) return 0;

    // Actual arrival/departure devem respeitar as mesmas regras se não forem "N/A"
    if (strcmp(actualDeparture, "N/A") != 0 && strcmp(actualArrival, "N/A") != 0) {
        if (!dataAnterior(actualDeparture, actualArrival)) return 0;
    }

    // Status-specific checks
    if (strcmp(status, "Cancelled") == 0) {
        if (strcmp(actualDeparture, "N/A") != 0 || strcmp(actualArrival, "N/A") != 0)
            return 0;
    } else if (strcmp(status, "Delayed") == 0) {
        if (dataAnterior(actualDeparture, departure) || dataAnterior(actualArrival, arrival))
            return 0;
    }

    return valido;
}
