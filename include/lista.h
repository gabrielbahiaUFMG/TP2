#ifndef LISTA_H
#define LISTA_H

#include "no.h"

class Lista {
private:
    No* primeiro;
    No* ultimo;
    int tamanho;

public:
    Lista();
    ~Lista();

    void inserir(int id);
    bool contem(int id);
    void limpar(); 
    
    No* getPrimeiro(); //retorna o primeiro nó válido
    int getTamanho();

    void remover(int id);
};

#endif