#include "../include/grafo.h"

Grafo::Grafo(int origens, int destinos, bool iniciar_com_matriz) {
    this->num_origens = origens;
    this->num_destinos = destinos;
    this->usa_matriz = iniciar_com_matriz;
    
    this->matriz_adj = nullptr;
    this->lista_adj = nullptr;

    if (usa_matriz) {
        alocarMatriz();
    } else {
        alocarLista();
    }
}

Grafo::~Grafo() {
    if (usa_matriz) liberarMatriz();
    else liberarLista();
}

//métodos de alocação de memória
void Grafo::alocarMatriz() {
    matriz_adj = new int*[num_origens];
    for (int i = 0; i < num_origens; i++) {
        // Cria cada coluna
        matriz_adj[i] = new int[num_destinos];
        for (int j = 0; j < num_destinos; j++) {
            matriz_adj[i][j] = 0; 
        }
    }
}

void Grafo::liberarMatriz() {
    if (matriz_adj != nullptr) {
        for (int i = 0; i < num_origens; i++) {
            delete[] matriz_adj[i];
        }
        delete[] matriz_adj;
        matriz_adj = nullptr;
    }
}

void Grafo::alocarLista() {
    lista_adj = new Lista*[num_origens];
    for (int i = 0; i < num_origens; i++) {
        lista_adj[i] = new Lista();
    }
}

void Grafo::liberarLista() {
    if (lista_adj != nullptr) {
        for (int i = 0; i < num_origens; i++) {
            delete lista_adj[i]; 
        }
        delete[] lista_adj;
        lista_adj = nullptr;
    }
}

//métodos de negócios
void Grafo::inserirAresta(int u, int v) {
    if (usa_matriz) {
        matriz_adj[u][v] = 1;
    } else {
        if (!lista_adj[u]->contem(v)) {
            lista_adj[u]->inserir(v);
        }
    }
}

bool Grafo::existeAresta(int u, int v) {
    if (usa_matriz) {
        return matriz_adj[u][v] == 1;
    } else {
        return lista_adj[u]->contem(v);
    }
}

void Grafo::removerAresta(int u, int v) {
    if (usa_matriz) {
        matriz_adj[u][v] = 0;
    } else {
        lista_adj[u]->remover(v);
    }
}

//conersões
void Grafo::converterParaMatriz() {
    if (usa_matriz) return; 

    alocarMatriz();

    for (int i = 0; i < num_origens; i++) {
        No* atual = lista_adj[i]->getPrimeiro();
        while (atual != nullptr) {
            matriz_adj[i][atual->id_destino] = 1;
            atual = atual->prox;
        }
    }

    liberarLista(); 
    usa_matriz = true;
}

void Grafo::converterParaLista() {
    if (!usa_matriz) return; //se já é lista, não faz nada

    alocarLista();

    for (int i = 0; i < num_origens; i++) {
        for (int j = 0; j < num_destinos; j++) {
            if (matriz_adj[i][j] == 1) {
                lista_adj[i]->inserir(j);
            }
        }
    }

    liberarMatriz(); 
    usa_matriz = false;
}

//método para retornar os vizinhos de um vértice
Lista* Grafo::getListaAdjacencia(int u) {
    if (!usa_matriz) {
        //se já for lista, apenas retorna o ponteiro direto
        return lista_adj[u];
    } else {
        //se for matriz, precisa construir uma lista temporária 
        Lista* vizinhos_temp = new Lista();
        for (int v = 0; v < num_destinos; v++) {
            if (matriz_adj[u][v] == 1) {
                vizinhos_temp->inserir(v);
            }
        }
        return vizinhos_temp;
    }
}

bool Grafo::isMatriz() {
    return usa_matriz;
}