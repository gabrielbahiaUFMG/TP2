#include "../include/tema.h"

// Construtor vazio
Tema::Tema() {
    this->id = -1;
    this->nome = "";
    this->tipo = "";
}

Tema::Tema(int id, std::string nome, std::string tipo) {
    this->id = id;
    this->nome = nome;
    this->tipo = tipo;
}

int Tema::getId() {
    return this->id;
}

std::string Tema::getNome() {
    return this->nome;
}

std::string Tema::getTipo() {
    return this->tipo;
}