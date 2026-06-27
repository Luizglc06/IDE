#ifndef HASH_HPP
#define HASH_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdint>
#include "registro.hpp"

using namespace std;

class BlacklistHash {
private:
    int M;
    vector< vector<Registro_IP> > tabela;

    int funcaoHash(uint32_t ip_numerico) {
        return ip_numerico % M;
    }

    uint32_t converterIPParaInteiro(string ipStr) {
        uint32_t resultado = 0;
        int deslocamento = 24; 

        stringstream fluxo(ipStr);
        string octeto_atual;
        
        while (getline(fluxo, octeto_atual, '.')) {
            uint32_t valor = stoi(octeto_atual);
            resultado = resultado | (valor << deslocamento);
            deslocamento -= 8;
        }

        return resultado;
    }

public:
    void inicializar(int tamanho) {
        M = tamanho;
        tabela.resize(M);
    }

    void inserir(string end_ip) {
        uint32_t ip_num = converterIPParaInteiro(end_ip);
        int indice = funcaoHash(ip_num);

        for (int i = 0; i < tabela[indice].size(); i++) {
            if (tabela[indice][i].get_end() == end_ip) {
                tabela[indice][i].aumentar_ameaca();
                return;
            }
        }

        Registro_IP novo_ofensor;
        novo_ofensor.inicializar(end_ip, 1);
        
        tabela[indice].push_back(novo_ofensor);
    }

    vector<Registro_IP> extrair_todos() {
        vector<Registro_IP> lista_plana;

        for (int i = 0; i < tabela.size(); i++) {
            for (int j = 0; j < tabela[i].size(); j++) {
                lista_plana.push_back(tabela[i][j]);
            }
        }

        return lista_plana;
    }
};

class RelatorioPericial {
private:
    vector<Registro_IP> ofensores;

    int particionar(int baixo, int alto) {
        int pivot = alto;
        int parede = baixo;
        
        for (int i = baixo; i < pivot; i++) {
            if (ofensores[i].get_ameaca() > ofensores[pivot].get_ameaca()) {
                swap(ofensores[i], ofensores[parede]);
                parede++;
            }
        }
        
        swap(ofensores[pivot], ofensores[parede]);
        return parede;
    }

    void quicksortRecursivo(int baixo, int alto) {
        if (baixo < alto) {
            int indicePivot = particionar(baixo, alto);
            
            quicksortRecursivo(baixo, indicePivot - 1);
            quicksortRecursivo(indicePivot + 1, alto);
        }
    }

public:
    void inicializar() {
        ofensores.clear();
    }

    void carregarDados(vector<Registro_IP> dados_brutos) {
        ofensores = dados_brutos;
    }

    void ordenarAmeacas() {
        if (!ofensores.empty()) {
            quicksortRecursivo(0, ofensores.size() - 1);
        }
    }

    void imprimirLaudo() {
        cout << "\n=== LAUDO PERICIAL: TOP ATACANTES (HASH + QUICKSORT) ===" << endl;
        
        if (ofensores.empty()) {
            cout << "Nenhum IP registrado." << endl;
        } else {
            for (int i = 0; i < ofensores.size(); i++) {
                cout << i + 1 << ". IP: " << ofensores[i].get_end() 
                     << " | Nivel de Ameaca: " << ofensores[i].get_ameaca() << endl;
            }
        }
        
        cout << "========================================================" << endl;
    }
};

#endif