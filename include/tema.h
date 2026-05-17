#ifndef TEMA_H
#define TEMA_H

#include <string>

class Tema {
private:
    int id;
    std::string nome;
    std::string tipo;

public:
    Tema(); 
    Tema(int id, std::string nome, std::string tipo);
    
    int getId();
    std::string getNome();
    std::string getTipo();
};

#endif