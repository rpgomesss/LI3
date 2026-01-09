#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <glib.h>
#include "io.h"
#include "parser.h"

#define MAX_ERROR_FILES 5

char *errorFilesNames[MAX_ERROR_FILES] = {
    "flights_errors.csv",
    "passengers_errors.csv",
    "airports_errors.csv",
    "aircrafts_errors.csv",
    "reservations_errors.csv"
};

FILE *error_files[MAX_ERROR_FILES] = {0};

FILE* getErrorFile(const char *name) {
    for (int i = 0; i < MAX_ERROR_FILES; i++) {
        if (strcmp(name, errorFilesNames[i]) == 0) {
            if (!error_files[i]) {
                char path[256];
                snprintf(path, sizeof(path), "resultados/%s", name);
                error_files[i] = fopen(path, "a");
                if (!error_files[i]) {
                    fprintf(stderr, "Erro ao abrir ficheiro %s\n", path);
                    return NULL;
                }
            }
            return error_files[i];
        }
    }
    return NULL;
}

void addErrorsFile(char *name, char *line) {
    FILE *f = getErrorFile(name);
    if (!f) return;
    fprintf(f, "%s\n", line);
}

void closeAllErrorFiles() {
    for (int i = 0; i < MAX_ERROR_FILES; i++) {
        if (error_files[i]) {
            fclose(error_files[i]);
            error_files[i] = NULL;
        }
    }
}

void loadDataset(Catalog *catalog, char *dataset_path) {
    if (!catalog || !dataset_path) return;

    DIR *dir = opendir(dataset_path);
    if (!dir) {
        perror("Error opening dataset directory");
        return;
    }

    char *files[5] = { NULL, NULL, NULL, NULL, NULL };
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        if (!strstr(entry->d_name, ".csv")) continue;

        char fullpath[512];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", dataset_path, entry->d_name);

        if (strcmp(entry->d_name, "airports.csv") == 0)
            files[0] = strdup(fullpath);
        else if (strcmp(entry->d_name, "aircrafts.csv") == 0)
            files[1] = strdup(fullpath);
        else if (strcmp(entry->d_name, "flights.csv") == 0)
            files[2] = strdup(fullpath);
        else if (strcmp(entry->d_name, "passengers.csv") == 0)
            files[3] = strdup(fullpath);
        else if (strcmp(entry->d_name, "reservations.csv") == 0)
            files[4] = strdup(fullpath);
    }

    closedir(dir);

    parser(catalog, files);
    finalizeCatalog(catalog);

    for (int i = 0; i < 5; i++)
        free(files[i]);
}


void writeQueryOutput(int lineNum, const char *output) {
    if (lineNum > 0) {

        char filePath[128];
        snprintf(filePath, sizeof(filePath),
                 "resultados/command%d_output.txt", lineNum);

        FILE *fp = fopen(filePath, "w");
        if (!fp) {
            perror("Error creating output file");
            return;
        }

        if (output && strlen(output) > 0) {
            fprintf(fp, "%s\n", output);
        } else {
            fprintf(fp, "\n");
        }

        fclose(fp);
    } else {

        if (output && strlen(output) > 0) {
            printf("\nOutput:\n%s\n", output);
        } else {
            printf("\nNenhum resultado encontrado.\n");
        }
    }
}

char getSeparatorAndNormalize(char *queryToken) {
    int len = strlen(queryToken);
    if (len > 0 && queryToken[len - 1] == 'S') {
        queryToken[len - 1] = '\0';  
        return '=';
    }
    return ';';
}

void executeQuery( int queryNum, char **args, int argc,
    int lineNum, Catalog *catalog, char separator) 
{
    char output[16000] = "";

    switch (queryNum) {

        /* -------- QUERY 1 -------- */
        case 1: {
            if (argc != 1) return;

            QueryResult1 *res =
                query1(args[0], getAirportsManager(catalog));

            formatQuery1(res, output, sizeof(output), separator);
            writeQueryOutput(lineNum, output);
            freeQueryResult1(res);
            break;
        }

        /* -------- QUERY 2 -------- */
        case 2: {
            QueryResult2 **res = NULL;
            int N;
            if (argc == 1){
                N = atoi(args[0]); 
                res = query2(getAircraftsManager(catalog), N, NULL);
            }
            else if (argc == 2){
                N = atoi(args[0]); 
                res = query2(getAircraftsManager(catalog), N, args[1]);
            }
            else
                return;

            formatQuery2(res, N, output, sizeof(output), separator);
            writeQueryOutput(lineNum, output);
            freeQueryResult2(res, N);
            break;
        }

        /* -------- QUERY 3 -------- */
        case 3: {
            if (argc != 2) return;

            QueryResult3 *res =
                query3(getAirportsManager(catalog),      
                       getFlightsManager(catalog),        
                       args[0],                         
                       args[1]);                          

            formatQuery3(res, output, sizeof(output), separator);
            writeQueryOutput(lineNum, output);
            freeQueryResult3(res);
            break;
        }

        /* -------- QUERY 4 -------- */
        case 4: {
            QueryResult4 *res;
            if(argc == 0) res = query4(getPassengersManager(catalog), NULL, NULL);
            else if (argc != 2) return;
            else res = query4(getPassengersManager(catalog), args[0], args[1]);

            formatQuery4(res, output, sizeof(output), separator);
            writeQueryOutput(lineNum, output);
            freeQueryResult4(res);
            break;
        }

        /* -------- QUERY 5 -------- */
        case 5: {
            if (argc != 1) return;

            int N = atoi(args[0]);
            QueryResult5 *res =
                query5(getFlightsManager(catalog), N);

            formatQuery5(res, output, sizeof(output), separator);
            writeQueryOutput(lineNum, output);
            freeQueryResult5(res);
            break;
        }

        /* -------- QUERY 6 -------- */
        case 6: {
            if (argc != 1) return;

            QueryResult6 *res =
                query6(getPassengersManager(catalog), args[0]);

            formatQuery6(res, output, sizeof(output), separator);
            writeQueryOutput(lineNum, output);
            freeQueryResult6(res);
            break;
        }

        default:
            fprintf(stderr, "Unknown query %d\n", queryNum);
    }
}

void processQueryLine(char *line, int lineNum, Catalog *catalog) {
    char *saveptr;

    /* primeiro token: número da query (ou número + S) */
    char *first = strtok_r(line, " ", &saveptr);
    if (!first) return;

    char separator = getSeparatorAndNormalize(first);
    int queryNum = atoi(first);

    /* resto da linha (pode conter espaços!) */
    char *rest = saveptr;
    if (rest && *rest == ' ') rest++;  // remover espaço inicial

    /* --- QUERY 6: país pode ter espaços --- */
    if (queryNum == 6) {
        if (!rest || *rest == '\0') return;

        char *args[1];
        args[0] = rest;

        executeQuery(queryNum, args, 1, lineNum, catalog, separator);
        return;
    }

        /* --- QUERY 2: airline pode ter espaços --- */
    if (queryNum == 2) {
        if (!rest) return;

        char *args[2];

        char *nTok = strtok_r(rest, " ", &saveptr);
        if (!nTok) return;

        char *manufaturer = saveptr;
        if (manufaturer && *manufaturer == ' ') manufaturer++;

        args[0] = nTok;
        args[1] = (manufaturer && *manufaturer) ? manufaturer : NULL;

        executeQuery(queryNum, args, args[1] ? 2 : 1, lineNum, catalog, separator);
        return;
    }

    /* --- OUTRAS QUERIES: parsing normal por espaços --- */
    char *tokens[3];
    int count = 0;

    char *tok = strtok_r(rest, " ", &saveptr);
    while (tok && count < 3) {
        tokens[count++] = tok;
        tok = strtok_r(NULL, " ", &saveptr);
    }

    executeQuery(
        queryNum,
        tokens,
        count,
        lineNum,
        catalog,
        separator
    );
}


void executeQueries(const char *filePath, Catalog *catalog) {
    if (!filePath || !catalog) return;

    FILE *fp = fopen(filePath, "r");
    if (!fp) {
        perror("Error opening queries file");
        return;
    }

    char line[256];
    int lineNum = 0;

    while (fgets(line, sizeof(line), fp)) {
        lineNum++;
        line[strcspn(line, "\n")] = '\0';

        if (strspn(line, " \t\r") == strlen(line))
            continue;

        processQueryLine(line, lineNum, catalog);
    }

    fclose(fp);
}

