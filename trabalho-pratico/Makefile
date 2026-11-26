# 1. Variáveis
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -D_DEFAULT_SOURCE -Iinclude `pkg-config --cflags glib-2.0` -MMD
LDFLAGS = `pkg-config --libs glib-2.0`

SRC    := $(wildcard src/*.c)
OBJ    := $(SRC:src/%.c=obj/%.o)
COMUNS := $(filter-out obj/main.o obj/main_testes.o, $(OBJ))

# 2. Alvo por omissão
.PHONY: all clean test
all: programa-principal programa-testes

# 3. Executáveis
programa-principal: obj/main.o $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

programa-testes: obj/main_testes.o $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

testes/testes: testes/testes.c $(COMUNS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

test: testes/testes
	./testes/testes

# 4. Regra de padrão
obj:
	mkdir -p $@

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

# 5. Limpeza
clean:
	rm -rf obj programa-principal programa-testes testes/testes testes/testes.d

# 6. Dependências automáticas (sempre no fim)
-include $(OBJ:obj/%.o=obj/%.d)