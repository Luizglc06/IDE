#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

class NoRede {
public:
    string ip;
    vector<NoRede*> conexoes;

    void inicializar(string novoIp) {
        ip = novoIp;
    }
};

class GrafoTraceroute {
public:
    vector<NoRede*> rede;

    void inicializar() {
        rede.clear();
    }

    NoRede* buscarNo(string ipProcurado) {
        for (int i = 0; i < rede.size(); i++) {
            if (rede[i]->ip == ipProcurado) {
                return rede[i];
            }
        }
        return nullptr;
    }

    void adicionarNo(string ip) {
        NoRede* existente = buscarNo(ip);
        
        if (existente == nullptr) {
            NoRede* novo = new NoRede();
            novo->inicializar(ip);
            rede.push_back(novo);
        }
    }

    void adicionarConexao(string ipOrigem, string ipDestino) {
        NoRede* no1 = buscarNo(ipOrigem);
        NoRede* no2 = buscarNo(ipDestino);

        if (no1 != nullptr && no2 != nullptr) {
            no1->conexoes.push_back(no2);
            no2->conexoes.push_back(no1);
        }
    }

    bool foiVisitado(vector<NoRede*> visitados, NoRede* no) {
        for (int i = 0; i < visitados.size(); i++) {
            if (visitados[i] == no) {
                return true;
            }
        }
        return false;
    }

    void rastrearAtaqueBFS(string ipOrigem, string ipDestino) {
        NoRede* inicio = buscarNo(ipOrigem);
        NoRede* alvo = buscarNo(ipDestino);

        if (inicio == nullptr || alvo == nullptr) {
            cout << "\n[ERRO] Origem ou Destino nao encontrados na topologia da rede.\n";
            return;
        }

        queue<NoRede*> fila;
        vector<NoRede*> visitados;
        vector<NoRede*> nosCaminho;
        vector<NoRede*> nosPai; 

        fila.push(inicio);
        visitados.push_back(inicio);

        bool encontrou = false;

        while (!fila.empty()) {
            NoRede* atual = fila.front();
            fila.pop();

            if (atual->ip == alvo->ip) {
                encontrou = true;
                break;
            }

            for (int i = 0; i < atual->conexoes.size(); i++) {
                NoRede* vizinho = atual->conexoes[i];
                
                if (!foiVisitado(visitados, vizinho)) {
                    visitados.push_back(vizinho);
                    fila.push(vizinho);
                    
                    nosCaminho.push_back(vizinho);
                    nosPai.push_back(atual);
                }
            }
        }

        if (encontrou) {
            cout << "\n[!] ROTA DO ATAQUE DETECTADA (Menor Caminho via BFS) [!]\n";
            
            vector<string> rotaFinal;
            NoRede* passo = alvo;
            
            rotaFinal.push_back(passo->ip);

            while (passo != inicio) {
                for (int i = 0; i < nosCaminho.size(); i++) {
                    if (nosCaminho[i] == passo) {
                        passo = nosPai[i];
                        rotaFinal.push_back(passo->ip);
                        break;
                    }
                }
            }

            cout << "Caminho de rede: ";
            for (int i = rotaFinal.size() - 1; i >= 0; i--) {
                cout << rotaFinal[i];
                if (i > 0) {
                    cout << " -> ";
                }
            }
            cout << "\n\n";
            
        } else {
            cout << "\nNenhuma rota possivel encontrada entre os IPs.\n";
        }
    }
};

#endif