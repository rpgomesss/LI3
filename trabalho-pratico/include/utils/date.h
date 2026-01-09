#ifndef DATE_H
#define DATE_H

typedef struct date Date;

Date* parse_date(char* date);

int date_compare(Date* a, Date* b);

Date* add_days(Date* date, int n);

Date* get_sunday(Date* date); 

int getWeekId(Date* date);

Date* getDateFromWeekId(int weekId);

#endif