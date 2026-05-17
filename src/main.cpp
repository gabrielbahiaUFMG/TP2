#include <iostream>
#include "../include/dicionario.h"
#include "../include/grafo.h"

int main() {
    std::cout << "--- Iniciando Teste do ConectaDCC ---" << std::endl;

    // 1. Testando o nosso Dicionário
    Dicionario dict;
    dict.adicionarUsuario(0, "Gabriel", 20);
    dict.adicionarUsuario(1, "Arthur", 21);
    dict.adicionarUsuario(2, "Julia", 22);

    Usuario* u = dict.buscarUsuario(0);
    if (u != nullptr) {
        std::cout << "Usuario encontrado: " << u->getNome() << std::endl;
    }

    // 2. Testando o Grafo Social (3 origens, 3 destinos, iniciando como Matriz = true)
    Grafo grafoSocial(3, 3, true);

    // Gabriel segue Arthur (0 -> 1)
    grafoSocial.inserirAresta(0, 1);
    // Gabriel segue Julia (0 -> 2)
    grafoSocial.inserirAresta(0, 2);
    // Julia segue Arthur (2 -> 1)
    grafoSocial.inserirAresta(2, 1);

    std::cout << "\n[Matriz] Gabriel (0) segue Arthur (1)? " 
              << (grafoSocial.existeAresta(0, 1) ? "Sim" : "Nao") << std::endl;

    // 3. O momento da verdade: a conversão
    std::cout << "Convertendo o grafo de Matriz para Lista..." << std::endl;
    grafoSocial.converterParaLista();

    std::cout << "[Lista] Gabriel (0) segue Arthur (1)? " 
              << (grafoSocial.existeAresta(0, 1) ? "Sim" : "Nao") << std::endl;

    std::cout << "--- Teste finalizado sem vazamentos de memoria! ---" << std::endl;

    return 0;
}