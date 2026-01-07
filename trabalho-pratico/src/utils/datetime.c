#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct datetime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Datetime;

char* datetimeToString(Datetime* date) {
    char *str = malloc(17);
    if (!str) return NULL;

    snprintf(str, 17, "%04d-%02d-%02d %02d:%02d",
             date->year, date->month, date->day,
             date->hour, date->minute);

    return str;
}

Datetime stringToDatetime (char* date) {
    Datetime dt;
    sscanf(date, "%d-%d-%d %d:%d",
           &dt.year, &dt.month, &dt.day,
           &dt.hour, &dt.minute);
    return dt;
}

int compareDates(Datetime a, Datetime b) {
    if (a.year != b.year) return a.year - b.year;
    if (a.month != b.month) return a.month - b.month;
    return a.day - b.day;
}

Datetime* parseDatetime(char *str) {
    if (!str) return NULL;

    Datetime* dt = malloc(sizeof(Datetime));
    if (!dt) return NULL;

    dt->year = dt->month = dt->day = dt->hour = dt->minute = 0;
    int parsed = sscanf(str, "%d-%d-%d %d:%d",
                        &dt->year, &dt->month, &dt->day,
                        &dt->hour, &dt->minute);
    if (parsed < 3) { free(dt); return NULL; }
    return dt;
}


int verifyDate(char *data) {
    if (!data || strlen(data) < 10) return 0;

    int ano, mes, dia, hora = 0, min = 0;
    if (sscanf(data, "%d-%d-%d %d:%d", &ano, &mes, &dia, &hora, &min) < 3) return 0;
    if (ano < 1900 || mes < 1 || mes > 12 || dia < 1 || dia > 31) return 0;
    if (hora < 0 || hora > 23 || min < 0 || min > 59) return 0;
    if (ano > 2025) return 0;
    if (ano == 2025 && mes > 9) return 0;
    if (ano == 2025 && mes == 9 && dia > 30) return 0;

    return 1;
}

int previousDate(char *d1, char *d2) {
    int ano1, mes1, dia1, hora1 = 0, min1 = 0;
    int ano2, mes2, dia2, hora2 = 0, min2 = 0;
    
    if (sscanf(d1, "%d-%d-%d %d:%d", &ano1, &mes1, &dia1, &hora1, &min1) < 3) return 0;
    if (sscanf(d2, "%d-%d-%d %d:%d", &ano2, &mes2, &dia2, &hora2, &min2) < 3) return 0;

    if (ano1 != ano2) return ano1 < ano2;
    if (mes1 != mes2) return mes1 < mes2;
    if (dia1 != dia2) return dia1 < dia2;
    if (hora1 != hora2) return hora1 < hora2;
    return min1 < min2;
}

int calculateDelayMinutes(Datetime* planned, Datetime* actual) {
    int planned_minutes =
        planned->year * 525600 +
        planned->month * 43200 +
        planned->day * 1440 +
        planned->hour * 60 +
        planned->minute;

    int actual_minutes =
        actual->year * 525600 +
        actual->month * 43200 +
        actual->day * 1440 +
        actual->hour * 60 +
        actual->minute;

    int diff = actual_minutes - planned_minutes;
    return diff > 0 ? diff : 0;
}

int date_to_int(const Datetime* dt) {
    if (!dt) return 0;

    return dt->year * 10000 +
           dt->month * 100 +
           dt->day;
}

void destroyDatetime(Datetime* dt) {
    if (!dt) return;
    free(dt);
}
