# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude `pkg-config --cflags glib-2.0`
LDFLAGS = `pkg-config --libs glib-2.0` -lm

# Pastas
SRC_DIR = src
OBJ_DIR = obj
RESULTS_DIR = resultados

# Cria pastas se não existirem
$(shell mkdir -p $(OBJ_DIR))

# Executáveis
EXECUTABLES = programa-principal programa-testes programa-interativo

# Ficheiros fonte e objetos
SRC_FILES := $(shell find $(SRC_DIR) -name '*.c')
OBJ_FILES := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))

# Filtra os mains para cada executável
MAIN_PRINCIPAL = $(OBJ_DIR)/main.o
MAIN_TESTES = $(OBJ_DIR)/main_testes.o
MAIN_INTERATIVO = $(OBJ_DIR)/main_interativo.o
COMMON_OBJS = $(filter-out $(MAIN_PRINCIPAL) $(MAIN_TESTES) $(MAIN_INTERATIVO), $(OBJ_FILES))

# Regra padrão - apenas o programa principal
all: programa-principal

# Regras individuais
principal: programa-principal
testes: programa-testes
interativo: programa-interativo

# Compilação dos executáveis
programa-principal: $(COMMON_OBJS) $(MAIN_PRINCIPAL)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

programa-testes: $(COMMON_OBJS) $(MAIN_TESTES)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

programa-interativo: $(COMMON_OBJS) $(MAIN_INTERATIVO)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

# Compilar objetos a partir dos .c
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Caminhos para dataset e queries
DATASET = ../../dataset-fase1/dataset-fase-1/sem_erros/
QUERIES = src/queries/inputs_fase1.txt

# Comandos run
run: programa-principal
	./programa-principal $(DATASET) $(QUERIES)

run_testes: programa-testes
	./programa-testes $(DATASET) $(QUERIES)

run_interativo: programa-interativo
	./programa-interativo $(DATASET) $(QUERIES)

# Limpeza
clean:
	rm -rf $(OBJ_DIR)
	rm -f $(RESULTS_DIR)/*.txt

# Limpeza total
fclean: clean
	rm -f $(EXECUTABLES)

# Recompilar tudo
rebuild: fclean all

.PHONY: all clean fclean rebuild principal testes interativo run run_testes run_interativo
