#include <stdlib.h>
#include <stdio.h>
#include "utils/date.h"

struct date {
    int days; // dias desde 1970-01-01
};

int is_leap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int days_before_year(int y) {
    return 365 * y + y/4 - y/100 + y/400;
}

int days_before_month(int y, int m) {
    int cum_days[] =
        {0,31,59,90,120,151,181,212,243,273,304,334};

    int d = cum_days[m-1];
    if (m > 2 && is_leap(y)) d++;
    return d;
}

Date* parse_date(char* s) {
    int y, m, d;
    if (!s || sscanf(s, "%d-%d-%d", &y, &m, &d) != 3) return NULL;

    Date* date = malloc(sizeof(Date));
    if (!date) return NULL;

    date->days =
        days_before_year(y - 1)
      + days_before_month(y, m)
      + d
      - days_before_year(1969);

    return date;
}

int date_compare(Date* a, Date* b) {
    return a->days - b->days;
}

Date* add_days(Date* date, int n) {
    date->days += n;
    return date;
}
Date* get_sunday(Date* date) {
    int weekday = (date->days + 3) % 7; // 0 = domingo
    date->days -= weekday;
    return date;
}

int getWeekId(Date* date) {
    if (!date) return -1;

    Date tmp = *date;   
    get_sunday(&tmp);

    return tmp.days;
}

Date* getDateFromWeekId(int weekId) {
    Date* d = malloc(sizeof(Date));
    d->days=weekId;
    return d;
}