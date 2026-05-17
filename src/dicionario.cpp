#include "../include/dicionario.h"

Dicionario::Dicionario() {
    this->capacidade_usuarios = 10;
    this->qtd_usuarios = 0;
    this->usuarios = new Usuario[capacidade_usuarios];

    this->capacidade_temas = 10;
    this->qtd_temas = 0;
    this->temas = new Tema[capacidade_temas];
}

Dicionario::~Dicionario() {
    delete[] usuarios;
    delete[] temas;
}

void Dicionario::realocarUsuarios() {
    this->capacidade_usuarios *= 2;
    Usuario* novo_vetor = new Usuario[capacidade_usuarios];
    
    for (int i = 0; i < qtd_usuarios; i++) {
        novo_vetor[i] = usuarios[i];
    }
    
    delete[] usuarios; 
    usuarios = novo_vetor; 
}

void Dicionario::realocarTemas() {
    this->capacidade_temas *= 2;
    Tema* novo_vetor = new Tema[capacidade_temas];
    
    for (int i = 0; i < qtd_temas; i++) {
        novo_vetor[i] = temas[i];
    }
    
    delete[] temas;
    temas = novo_vetor;
}

void Dicionario::adicionarUsuario(int id, std::string nome, int idade) {
    if (qtd_usuarios == capacidade_usuarios) {
        realocarUsuarios();
    }
    usuarios[qtd_usuarios] = Usuario(id, nome, idade);
    qtd_usuarios++;
}

Usuario* Dicionario::buscarUsuario(int id) {
    for (int i = 0; i < qtd_usuarios; i++) {
        if (usuarios[i].getId() == id) {
            return &usuarios[i];
        }
    }
    return nullptr; 
}

void Dicionario::adicionarTema(int id, std::string nome, std::string tipo) {
    if (qtd_temas == capacidade_temas) {
        realocarTemas();
    }
    temas[qtd_temas] = Tema(id, nome, tipo);
    qtd_temas++;
}

Tema* Dicionario::buscarTema(int id) {
    for (int i = 0; i < qtd_temas; i++) {
        if (temas[i].getId() == id) {
            return &temas[i];
        }
    }
    return nullptr;
}

int Dicionario::getQtdUsuarios() {
    return this->qtd_usuarios;
}

int Dicionario::getQtdTemas() {
    return this->qtd_temas;
}