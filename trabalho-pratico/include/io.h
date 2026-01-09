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

/**
 * @brief Loads the dataset into the catalog.
 * @param catalog Pointer to a Catalog object.
 * @param dataset_path Path to the dataset directory.
 */
void loadDataset(Catalog *catalog, char *dataset_path);

/**
 * @brief Executes all queries from a file.
 * @param filePath Path to the file containing the queries.
 * @param catalog Pointer to a Catalog object.
 */
void executeQueries(const char *filePath, Catalog *catalog);

/**
 * @brief Processes a single line from the queries file.
 * @param line Line read from the queries file.
 * @param lineNum Line number in the file.
 * @param catalog Pointer to a Catalog object.
 */
void processQueryLine(char *line, int lineNum, Catalog *catalog);

/**
 * @brief Executes a specific query with given arguments.
 * @param queryNum Query number.
 * @param args Array of argument strings for the query.
 * @param argc Number of arguments.
 * @param lineNum Line number in the queries file .
 * @param catalog Pointer to a Catalog object.
 * @param separator Separator character for output formatting.
 */
void executeQuery(int queryNum, char **args, int argc,
                  int lineNum, Catalog *catalog, char separator);



#endif