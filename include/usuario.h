#ifndef USUARIO_H
#define USUARIO_H

#include <string>

class Usuario {
private:
    int id;
    std::string nome;
    int idade;

public:
    Usuario(); 
    Usuario(int id, std::string nome, int idade);
    
    int getId();
    std::string getNome();
    int getIdade();
};

#endif