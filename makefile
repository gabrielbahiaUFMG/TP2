CC = g++
CFLAGS = -Wall -Wextra -g -std=c++11
SRC = src
OBJ = obj
INC = include
BIN = bin

OBJS = $(OBJ)/no.o $(OBJ)/lista.o $(OBJ)/usuario.o $(OBJ)/tema.o $(OBJ)/dicionario.o $(OBJ)/grafo.o $(OBJ)/main.o

all: $(BIN)/tp2.out

$(BIN)/tp2.out: $(OBJS)
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN)/tp2.out

$(OBJ)/%.o: $(SRC)/%.cpp
	mkdir -p $(OBJ)
	$(CC) $(CFLAGS) -I$(INC) -c $< -o $@

clean:
	rm -rf $(OBJ) $(BIN)