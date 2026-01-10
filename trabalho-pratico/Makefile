# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g `pkg-config --cflags glib-2.0`
LDFLAGS = `pkg-config --libs glib-2.0` -lm

# Pastas
SRC_DIR = src
TEST_DIR = tests
OBJ_DIR = obj
RESULTS_DIR = resultados

# Cria pastas se não existirem
$(shell mkdir -p $(OBJ_DIR) $(RESULTS_DIR))

# Executáveis
EXECUTABLES = programa-principal programa-testes programa-interativo

# Ficheiros fonte e objetos
SRC_FILES := $(shell find $(SRC_DIR) -name '*.c')
OBJ_FILES := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))

TEST_SRC_FILES := $(shell find $(TEST_DIR) -name '*.c')
TEST_OBJ_FILES := $(patsubst $(TEST_DIR)/%.c,$(OBJ_DIR)/tests/%.o,$(TEST_SRC_FILES))

# Main objects
MAIN_PRINCIPAL = $(OBJ_DIR)/main.o
MAIN_TESTES = $(OBJ_DIR)/tests/main_tests.o
MAIN_INTERATIVO = $(OBJ_DIR)/interactive/main_interactive.o

# Objetos comuns (todos exceto os mains)
COMMON_OBJS = $(filter-out $(MAIN_PRINCIPAL) $(MAIN_INTERATIVO) $(MAIN_TESTES), $(OBJ_FILES))

# Regra padrão
all: programa-principal programa-testes programa-interativo

# Regras individuais
principal: programa-principal
testes: programa-testes
interativo: programa-interativo

# Compilação dos executáveis
programa-principal: $(COMMON_OBJS) $(MAIN_PRINCIPAL)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(MAIN_PRINCIPAL) $(LDFLAGS) -o $@

programa-testes: $(COMMON_OBJS) $(TEST_OBJ_FILES)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(TEST_OBJ_FILES) $(LDFLAGS) -o $@

programa-interativo: $(COMMON_OBJS) $(MAIN_INTERATIVO)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(MAIN_INTERATIVO) $(LDFLAGS) -o $@

# Compilar objetos a partir dos .c
# Para src/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Para tests/
$(OBJ_DIR)/tests/%.o: $(TEST_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Run commands
DATASET = dataset-fase-2/sem_erros/
QUERIES = inputs_fase2.txt
EXPECTED = resultados-esperados

run: programa-principal
	./programa-principal $(DATASET) $(QUERIES)

runtestes: programa-testes
	./programa-testes $(DATASET) $(QUERIES) $(EXPECTED)

runinterativo: programa-interativo
	./programa-interativo

valgrind: programa-principal
	valgrind --leak-check=full --show-leak-kinds=all \
	         --track-origins=yes --verbose \
	         ./programa-principal $(DATASET) $(QUERIES)

# Report
REPORT_SRC = report/main.typ
REPORT_OUT = relatorio-fase2.pdf

check-typst:
	@command -v typst >/dev/null 2>&1 || \
		(echo "Erro: Typst não está instalado"; exit 1)

report: check-typst
	typst compile $(REPORT_SRC) $(REPORT_OUT)

report-watch: check-typst
	typst watch $(REPORT_SRC) $(REPORT_OUT)


clean:
	rm -rf $(OBJ_DIR)
	rm -f $(RESULTS_DIR)/*

fclean: clean
	rm -f $(EXECUTABLES)

rebuild: fclean all

.PHONY: all clean fclean rebuild principal testes interativo run runtestes runinterativo report report-watch check-typst
