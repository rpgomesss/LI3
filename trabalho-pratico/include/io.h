#ifndef IO_H
#define IO_H

#include "catalog.h"
#include "queries.h"


/**
 * @brief Adds a line to the corresponding error file.
 *
 * @param name Name of the error file.
 * @param line Line to append.
 */
void addErrorsFile(char* name, char* line);

/**
 * @brief Closes all opened error files.
 */
void closeAllErrorFiles();

void loadDataset(Catalog *catalog, char *dataset_path);

void executeQueries(const char *filePath, Catalog *catalog);

void processQueryLine(char *line, int lineNum, Catalog *catalog);

void executeQuery( int queryNum, char **args, int argc,
    int lineNum, Catalog *catalog, char separator);



#endif