#include "../include/usuario.h"

//construtor vazio 
Usuario::Usuario() {
    this->id = -1;
    this->nome = "";
    this->idade = 0;
}

Usuario::Usuario(int id, std::string nome, int idade) {
    this->id = id;
    this->nome = nome;
    this->idade = idade;
}

int Usuario::getId() {
    return this->id;
}

std::string Usuario::getNome() {
    return this->nome;
}

int Usuario::getIdade() {
    return this->idade;
}