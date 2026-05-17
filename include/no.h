#ifndef NO_H
#define NO_H

class No {
public:
    int id_destino; //guarda o ID do amigo ou do tema
    No* prox;       //ponteiro para o próximo nó da lista

    No(int id);
};

#endif