CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=gnu11 -Icriptografia -IcasamentoPadrao

# Fontes da raiz, da Parte B (criptografia) e da Parte A (casamento)
SRC = main.c \
      criptografia/criptografia.c \
      criptografia/gerenciarMenu.c \
      casamentoPadrao/bm_horspool.c \
      casamentoPadrao/forca_bruta.c \
      casamentoPadrao/gerenciarMenuCasamento.c

# Quando o seu colega entregar o 2o algoritmo, adicione-o na lista SRC acima:
# casamento/segundo_algoritmo.c

OBJ = $(SRC:.c=.o)
TARGET = p

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) resultados_benchmark.csv grafico_comparacao.png