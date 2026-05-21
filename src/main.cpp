#include <iostream>
#include <string>
#include <sstream>
#include "../include/dicionario.h"
#include "../include/grafo.h"

class ListaComandos {
public:
    std::string* comandos;
    int capacidade;
    int quantidade;

    ListaComandos() {
        capacidade = 100;
        quantidade = 0;
        comandos = new std::string[capacidade];
    }
    ~ListaComandos() {
        delete[] comandos;
    }
    void adicionar(std::string linha) { 
        if (quantidade == capacidade) {
            capacidade *= 2;
            std::string* novo = new std::string[capacidade];
            for (int i = 0; i < quantidade; i++) {
                novo[i] = comandos[i];
            }
            delete[] comandos;
            comandos = novo;
        }
        comandos[quantidade++] = linha;
    }
};

int main() {
    ListaComandos linhas;
    std::string linha;
    
    int total_usuarios = 0;
    int total_temas = 0;

    while (std::getline(std::cin, linha)) {
        if (linha.empty() || linha[0] == '\r') continue;
        
        linhas.adicionar(linha);
        
        if (linha[0] == 'U') total_usuarios++;
        else if (linha[0] == 'T') total_temas++;
    }

    Dicionario dict;
    bool inicia_matriz = false; 
    if (linhas.quantidade > 0 && linhas.comandos[0] == "A M") {
        inicia_matriz = true;
    }

    Grafo grafoSocial(total_usuarios, total_usuarios, inicia_matriz);
    Grafo grafoTemas(total_usuarios, total_temas, inicia_matriz);

    for (int i = 0; i < linhas.quantidade; i++) {
        std::string cmd_atual = linhas.comandos[i];
        std::stringstream ss(cmd_atual);
        std::string tipo;
        ss >> tipo;

        if (tipo == "A") {
            std::string modo;
            ss >> modo;
            if (modo == "M") {
                grafoSocial.converterParaMatriz();
                grafoTemas.converterParaMatriz();
            } else if (modo == "L") {
                grafoSocial.converterParaLista();
                grafoTemas.converterParaLista();
            }
            std::cout << cmd_atual << std::endl;
        } 
        else if (tipo == "T") {
            std::string nome, tipo_tema;
            ss >> nome >> tipo_tema;
            
            int id_tema = dict.getQtdTemas(); 
            dict.adicionarTema(id_tema, nome, tipo_tema);
            std::cout << "T " << id_tema << std::endl;
        }
        else if (tipo == "U") {
            std::string nome;
            int idade;
            ss >> nome >> idade;
            
            int id_usuario = dict.getQtdUsuarios();
            dict.adicionarUsuario(id_usuario, nome, idade);
            
            int id_tema_interesse;
            while (ss >> id_tema_interesse) {
                grafoTemas.inserirAresta(id_usuario, id_tema_interesse);
            }
            std::cout << "U " << id_usuario << std::endl;
        }
        else if (tipo == "S") {
            int id1, id2;
            ss >> id1 >> id2;
            grafoSocial.inserirAresta(id1, id2);
            
            Usuario* u1 = dict.buscarUsuario(id1);
            Usuario* u2 = dict.buscarUsuario(id2);
            std::cout << "S " << u1->getNome() << " " << u2->getNome() << std::endl;
        }
        else if (tipo == "R") {
            int id1, id2;
            ss >> id1 >> id2;
            grafoSocial.removerAresta(id1, id2);
            
            Usuario* u1 = dict.buscarUsuario(id1);
            Usuario* u2 = dict.buscarUsuario(id2);
            std::cout << "R " << u1->getNome() << " " << u2->getNome() << std::endl;
        }
        else if (tipo == "Q") {
            int id1, id2;
            ss >> id1 >> id2;
            
            bool segue1 = grafoSocial.existeAresta(id1, id2);
            bool segue2 = grafoSocial.existeAresta(id2, id1);
            int valor = 0;
            
            if (segue1 && segue2) valor = 3;
            else if (segue2) valor = 2;
            else if (segue1) valor = 1;
            
            Usuario* u1 = dict.buscarUsuario(id1);
            Usuario* u2 = dict.buscarUsuario(id2);
            std::cout << "Q " << u1->getNome() << " " << u2->getNome() << " " << valor << std::endl;
        }
        else if (tipo == "G") {
            int id_u, id_t;
            ss >> id_u >> id_t;
            
            int valor = grafoTemas.existeAresta(id_u, id_t) ? 1 : 0;
            
            Usuario* u = dict.buscarUsuario(id_u);
            Tema* t = dict.buscarTema(id_t);
            std::cout << "G " << u->getNome() << " " << t->getNome() << " " << valor << std::endl;
        }
        else if (tipo == "F") {
            int id_t;
            ss >> id_t;
            
            int pop = 0;
            for (int j = 0; j < dict.getQtdUsuarios(); j++) {
                if (grafoTemas.existeAresta(j, id_t)) {
                    pop++;
                }
            }
            Tema* t = dict.buscarTema(id_t);
            std::cout << "F " << t->getNome() << " " << pop << std::endl;
        }
        else if (tipo == "LT") {
            int id_u;
            ss >> id_u;
            Usuario* u = dict.buscarUsuario(id_u);
            std::cout << "LT " << u->getNome();
            
            for (int i = 0; i < dict.getQtdTemas(); i++) {
                if (grafoTemas.existeAresta(id_u, i)) {
                    Tema* t = dict.buscarTema(i);
                    std::cout << " " << t->getNome();
                }
            }
            std::cout << std::endl;
        }
        else if (tipo == "LC") {
            int id_u;
            ss >> id_u;
            Usuario* u = dict.buscarUsuario(id_u);
            std::cout << "LC " << u->getNome();
            
            for (int i = 0; i < dict.getQtdUsuarios(); i++) {
                if (grafoSocial.existeAresta(i, id_u)) {
                    Usuario* seguidor = dict.buscarUsuario(i);
                    std::cout << " " << seguidor->getNome();
                }
            }
            std::cout << std::endl;
        }
        else if (tipo == "LS") {
            int id_u;
            ss >> id_u;
            Usuario* u = dict.buscarUsuario(id_u);
            std::cout << "LS " << u->getNome();
            
            for (int i = 0; i < dict.getQtdUsuarios(); i++) {
                if (grafoSocial.existeAresta(id_u, i)) {
                    Usuario* seguido = dict.buscarUsuario(i);
                    std::cout << " " << seguido->getNome();
                }
            }
            std::cout << std::endl;
        }
        else if (tipo == "LA") {
            int id_u;
            ss >> id_u;
            Usuario* u = dict.buscarUsuario(id_u);
            std::cout << "LA " << u->getNome();
            
            for (int i = 0; i < dict.getQtdUsuarios(); i++) {
                if (grafoSocial.existeAresta(id_u, i) && grafoSocial.existeAresta(i, id_u)) {
                    Usuario* amigo = dict.buscarUsuario(i);
                    std::cout << " " << amigo->getNome();
                }
            }
            std::cout << std::endl;
        }
        //ponto extra
        else if (tipo == "P") {
            int id_u, topk;
            double peso_prox, peso_afin;
            ss >> id_u >> topk >> peso_prox >> peso_afin;

            int num_usuarios = dict.getQtdUsuarios();
            int num_temas = dict.getQtdTemas();

            //calcular as distâncias do grafo social
            int* dist = new int[num_usuarios];
            for (int i = 0; i < num_usuarios; i++) dist[i] = -1; // 
            
            int* fila = new int[num_usuarios];
            int inicio = 0, fim = 0;

            dist[id_u] = 0;
            fila[fim++] = id_u; 

            while (inicio < fim) {
                int atual = fila[inicio++]; 
                for (int vizinho = 0; vizinho < num_usuarios; vizinho++) {
                    if (grafoSocial.existeAresta(atual, vizinho) && dist[vizinho] == -1) {
                        dist[vizinho] = dist[atual] + 1;
                        fila[fim++] = vizinho;
                    }
                }
            }

            //coletar os candidatos válidos e calcular os scores
            int* validos_id = new int[num_usuarios];
            double* validos_score = new double[num_usuarios];
            int qtd_validos = 0;

            for (int v = 0; v < num_usuarios; v++) {
                if (v == id_u) continue; //não pode ser ele mesmo
                if (grafoSocial.existeAresta(id_u, v)) continue; //não pode ser alguém que ele já segue

                //calcula proximidade
                double prox = 0.0;
                if (dist[v] > 0) {
                    prox = 2.0 / dist[v];
                }

                //calcula afinidade (interseção / união dos temas)
                int intersec = 0;
                int uniao = 0;
                for (int t = 0; t < num_temas; t++) {
                    bool tem_u = grafoTemas.existeAresta(id_u, t);
                    bool tem_v = grafoTemas.existeAresta(v, t);
                    
                    if (tem_u && tem_v) intersec++;
                    if (tem_u || tem_v) uniao++;
                }
                double afin = (uniao == 0) ? 0.0 : (double)intersec / uniao;

                //nota final
                double score = (peso_prox * prox) + (peso_afin * afin);
                
                validos_id[qtd_validos] = v;
                validos_score[qtd_validos] = score;
                qtd_validos++;
            }

            //ordenação (bubble Sort)
            for (int i = 0; i < qtd_validos - 1; i++) {
                for (int j = 0; j < qtd_validos - i - 1; j++) {
                    bool troca = false;
                    
                    //pega o valor absoluto da diferença entre as notas
                    double diferenca = validos_score[j] - validos_score[j+1];
                    if (diferenca < 0) diferenca = -diferenca;
                    
                    if (diferenca < 0.00001) {
                        if (validos_id[j] > validos_id[j+1]) {
                            troca = true;
                        }
                    } 
                    else if (validos_score[j] < validos_score[j+1]) {
                        troca = true;
                    }
                    
                    if (troca) {
                        //troca o score
                        double temp_score = validos_score[j];
                        validos_score[j] = validos_score[j+1];
                        validos_score[j+1] = temp_score;
                        //troca o ID correspondente
                        int temp_id = validos_id[j];
                        validos_id[j] = validos_id[j+1];
                        validos_id[j+1] = temp_id;
                    }
                }
            }

            // imprimir o resultado
            Usuario* user_u = dict.buscarUsuario(id_u);
            std::cout << "P " << user_u->getNome();
            
            int limite = (topk < qtd_validos) ? topk : qtd_validos;
            for (int i = 0; i < limite; i++) {
                Usuario* recomendado = dict.buscarUsuario(validos_id[i]);
                std::cout << " " << recomendado->getNome();
            }
            std::cout << std::endl;

            delete[] dist;
            delete[] fila;
            delete[] validos_id;
            delete[] validos_score;
        }
    }
        
    return 0;

}