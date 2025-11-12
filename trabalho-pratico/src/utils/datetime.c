#include <stdio.h>
#include <stdlib.h>

typedef struct datetime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Datetime;

char* datetimeToString(Datetime date) {
    char *str = malloc(17);
    if (!str) return NULL;

    snprintf(str, 17, "%04d-%02d-%02d %02d:%02d",
             date.year, date.month, date.day,
             date.hour, date.minute);

    return str;
}