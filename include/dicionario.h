#ifndef DICIONARIO_H
#define DICIONARIO_H

#include "usuario.h"
#include "tema.h"

class Dicionario {
private:
    Usuario* usuarios;
    int capacidade_usuarios;
    int qtd_usuarios;

    Tema* temas;
    int capacidade_temas;
    int qtd_temas;

    //métodos privados para dobrar o tamanho do vetor
    void realocarUsuarios();
    void realocarTemas();

public:
    Dicionario();  
    ~Dicionario(); 

    void adicionarUsuario(int id, std::string nome, int idade);
    Usuario* buscarUsuario(int id);

    void adicionarTema(int id, std::string nome, std::string tipo);
    Tema* buscarTema(int id);

    int getQtdUsuarios();
    int getQtdTemas();
};

#endif