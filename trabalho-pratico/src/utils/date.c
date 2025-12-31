#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils/date.h"

struct date {
    int year;
    int month;
    int day;
};

Date* parse_date(char* date) {
    if (!date) return NULL;

    Date* d = malloc(sizeof(Date));
    if (!d) return NULL;

    sscanf(date, "%d-%d-%d", &d->year, &d->month, &d->day);
    return d;
}

int date_compare(Date* a, Date* b) {
    if (!a || !b) return 0;

    if (a->year != b->year)
        return a->year - b->year;
    if (a->month != b->month)
        return a->month - b->month;
    return a->day - b->day;
}

int is_leap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int year, int month) {
    static int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && is_leap(year)) return 29;
    return days[month - 1];
}

Date* add_days(Date* date, int n) {
    if (!date || n < 0) return NULL;

    Date* d = malloc(sizeof(Date));
    *d = *date;

    while (n--) {
        d->day++;
        if (d->day > days_in_month(d->year, d->month)) {
            d->day = 1;
            d->month++;
            if (d->month > 12) {
                d->month = 1;
                d->year++;
            }
        }
    }

    free(date);
    return d;
}

Date* get_sunday(Date* date) {
    if (!date) return NULL;

    struct tm tm = {0};
    tm.tm_year = date->year - 1900;
    tm.tm_mon  = date->month - 1;
    tm.tm_mday = date->day;

    mktime(&tm);  // normaliza e calcula tm_wday

    int diff = tm.tm_wday; // quantos dias recuar até domingo

    Date* d = malloc(sizeof(Date));
    *d = *date;

    while (diff--) {
        d->day--;
        if (d->day == 0) {
            d->month--;
            if (d->month == 0) {
                d->month = 12;
                d->year--;
            }
            d->day = days_in_month(d->year, d->month);
        }
    }

    free(date);
    return d;
}
