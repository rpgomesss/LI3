#define _POSIX_C_SOURCE 200809L
#include <time.h>
#include <stdio.h>
#include <string.h>
#include "catalog.h"
#include "io.h"

#define MAX_LINE 256

void queriesTime(double *times, const char *queries_file, Catalog *catalog) {
    FILE *fp = fopen(queries_file, "r");
    if (!fp) {
        perror("Error opening queries file");
        return;
    }

    char line[MAX_LINE];
    int lineNum = 0;

    while (fgets(line, sizeof(line), fp)) {
        lineNum++;
        line[strcspn(line, "\n")] = '\0';

        if (strspn(line, " \t\r") == strlen(line))
            continue;

        char lineCopy[MAX_LINE];
        strcpy(lineCopy, line);

        char *token = strtok(lineCopy, " ");
        if (!token) continue;

        int qnum = atoi(token);

        struct timespec start, end;
        clock_gettime(CLOCK_REALTIME, &start);

        processQueryLine(line, lineNum, catalog);

        clock_gettime(CLOCK_REALTIME, &end);
        double elapsed =
            (end.tv_sec - start.tv_sec) +
            (end.tv_nsec - start.tv_nsec) / 1e9;

        if (qnum >= 1 && qnum <= 6)
            times[qnum - 1] += elapsed;
    }

    fclose(fp);
}
