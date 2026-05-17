#include "../include/lista.h"

Lista::Lista() {
    //criação da "célula cabeça" (nó fantasma) 
    primeiro = new No(-1); 
    ultimo = primeiro;
    tamanho = 0;
}

Lista::~Lista() {
    limpar();
    delete primeiro; //apaga a célula cabeça quando a lista morre
}

void Lista::limpar() {
    No* p = primeiro->prox;
    while (p != nullptr) {
        primeiro->prox = p->prox;
        delete p;
        p = primeiro->prox;
    }
    ultimo = primeiro;
    tamanho = 0;
}

void Lista::inserir(int id) {
    //insere sempre no final da lista
    ultimo->prox = new No(id);
    ultimo = ultimo->prox;
    tamanho++;
}

bool Lista::contem(int id) {
    //busca linear na lista encadeada
    No* p = primeiro->prox;
    while (p != nullptr) {
        if (p->id_destino == id) {
            return true;
        }
        p = p->prox;
    }
    return false;
}

No* Lista::getPrimeiro() {
    //retorna o nó logo após a célula cabeça
    return primeiro->prox; 
}

void Lista::remover(int id) {
    No* ant = primeiro;
    No* atual = primeiro->prox;
    while (atual != nullptr) {
        if (atual->id_destino == id) {
            ant->prox = atual->prox;
            if (atual == ultimo) {
                ultimo = ant;
            }
            delete atual;
            tamanho--;
            return; 
        }
        ant = atual;
        atual = atual->prox;
    }
}

int Lista::getTamanho() {
    return tamanho;
}

