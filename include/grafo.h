#ifndef GRAFO_H
#define GRAFO_H

#include "lista.h"

class Grafo {
private:
    int num_origens;
    int num_destinos;
    bool usa_matriz; //true = matriz, false = lista

    int** matriz_adj;
    Lista** lista_adj;

    void alocarMatriz();
    void liberarMatriz();
    void alocarLista();
    void liberarLista();

public:
    Grafo(int origens, int destinos, bool iniciar_com_matriz);
    ~Grafo();

    void inserirAresta(int u, int v);
    bool existeAresta(int u, int v);

    void converterParaMatriz();
    void converterParaLista();

    void removerAresta(int u, int v);

    Lista* getListaAdjacencia(int u);

    bool isMatriz();
};

#endif