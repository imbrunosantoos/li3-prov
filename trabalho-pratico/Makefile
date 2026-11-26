# 1. Variáveis
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2 -D_DEFAULT_SOURCE -Iinclude `pkg-config --cflags glib-2.0` -MMD
LDFLAGS = `pkg-config --libs glib-2.0`

SRC    := $(wildcard src/*.c)
OBJ    := $(SRC:src/%.c=obj/%.o)
COMUNS := $(filter-out obj/main.o obj/main_testes.o obj/main_interativo.o, $(OBJ))

# 2. Alvo por omissão
.PHONY: all clean test debug
all: programa-principal programa-testes programa-interativo

# 3. Executáveis
programa-principal: obj/main.o $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

programa-testes: obj/main_testes.o $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

programa-interativo: obj/main_interativo.o $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

testes/testes: testes/testes.c $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

test: testes/testes
	./testes/testes

debug: clean
	$(MAKE) all CFLAGS="$(CFLAGS) -g -O0"

# 4. Regra de padrão
obj:
	mkdir -p $@

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

# 5. Limpeza
clean:
	rm -rf obj programa-principal programa-testes programa-interativo testes/testes testes/testes.d

# 6. Dependências automáticas (sempre no fim)
-include $(OBJ:obj/%.o=obj/%.d)