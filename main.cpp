#include <iostream>
#include <string>
#include <fstream>
#include <sstream> 

#include "registro.hpp"
#include "avl.hpp"
#include "hash.hpp"
#include "grafo.hpp"

using namespace std;

void carregarDadosDaRede(string nomeArquivo, ArvoreAVL& arvore, GrafoTraceroute& grafo, BlacklistHash& hash) {
    ifstream arquivo;
    arquivo.open(nomeArquivo);

    if (!arquivo.is_open()) {
        cout << "\n[ERRO] Nao foi possivel abrir o arquivo: " << nomeArquivo << "\n";
        cout << "Certifique-se de que ele esta na mesma pasta do executavel.\n";
        return;
    }

    string linha;
    string ipAnterior = ""; 
    int linhasLidas = 0;

    while (getline(arquivo, linha)) {
        
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        
        if (linha.empty()) {
            continue;
        }

        string ipAtual = linha;

        arvore.inserirIP(ipAtual);
        hash.inserir(ipAtual);

        grafo.adicionarNo(ipAtual);

        if (ipAnterior != "") {
            grafo.adicionarConexao(ipAnterior, ipAtual);
        }
        
        ipAnterior = ipAtual; 
        linhasLidas++;
    }

    arquivo.close();
    cout << "\nSUCESSO!!! Base de dados carregada! " << linhasLidas << " IPs processados.\n";
}

int main() {
    ArvoreAVL sistemaLog;
    GrafoTraceroute sistemaRotas;
    BlacklistHash sistemaHash;
    RelatorioPericial perito;
    
    sistemaLog.inicializar();
    sistemaRotas.inicializar();
    sistemaHash.inicializar(97); 
    perito.inicializar();

    int opcao = -1;

    while (opcao != 0) {
        cout << "\n===================================================\n";
        cout << "  SISTEMA IDS - DETECCAO E RASTREAMENTO DE REDE    \n";
        cout << "===================================================\n";
        cout << "1 - Carregar dados do arquivo (logs.csv)\n";
        cout << "2 - Exibir Relatorio Geral de IPs (AVL)\n";
        cout << "3 - Buscar IP Suspeito (AVL)\n";
        cout << "4 - Gerar Laudo de Top Atacantes (Hash/QuickSort)\n";
        cout << "5 - Rastrear Origem do Ataque (Grafo/BFS)\n";
        cout << "0 - Encerrar Sistema\n";
        cout << "===================================================\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1: {
                carregarDadosDaRede("logs.csv", sistemaLog, sistemaRotas, sistemaHash);
                break;
            }
            case 2: {
                sistemaLog.exibirLogCompleto();
                break;
            }
            case 3: {
                string ipBusca;
                
                cout << "Digite o IP para buscar: ";
                cin >> ipBusca;
                
                sistemaLog.buscarIP(ipBusca);
                break;
            }
            case 4: {
                vector<Registro_IP> dados_extraidos = sistemaHash.extrair_todos();
                perito.carregarDados(dados_extraidos);
                perito.ordenarAmeacas();
                perito.imprimirLaudo();
                break;
            }
            case 5: {
                string ipAtacante;
                string ipServidor;
                
                cout << "Digite o IP de Origem (Ex Atacante: 10.0.0.5): ";
                cin >> ipAtacante;
                
                cout << "Digite o IP de Destino (Ex Servidor: 8.8.8.8): ";
                cin >> ipServidor;
                
                sistemaRotas.rastrearAtaqueBFS(ipAtacante, ipServidor);
                break;
            }
            case 0: {
                cout << "Desligando os modulos IDS...\n";
                break;
            }
            default: {
                cout << "Opcao invalida. Tente novamente.\n";
                break;
            }
        }
    }

    return 0;
}