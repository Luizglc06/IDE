#ifndef AVL_HPP
#define AVL_HPP

#include <iostream>
#include <string>
#include <algorithm>
#include "registro.hpp"

using namespace std;

class NoAVL {
public:
    Registro_IP* dado;
    NoAVL* esquerdo;
    NoAVL* direito;
    int altura;

    void inicializar(string ip) {
        dado = new Registro_IP();
        dado->inicializar(ip, 1);
        
        esquerdo = nullptr;
        direito = nullptr;
        altura = 1;
    }
};

class ArvoreAVL {
private:
    NoAVL* raiz;

    int altura(NoAVL* no) {
        if (no == nullptr) {
            return 0;
        }
        return no->altura;
    }

    int fatorBalanceamento(NoAVL* no) {
        if (no == nullptr) {
            return 0;
        }
        return altura(no->esquerdo) - altura(no->direito);
    }

    void atualizarAltura(NoAVL* no) {
        no->altura = 1 + max(altura(no->esquerdo), altura(no->direito));
    }

    NoAVL* rotacionarDireita(NoAVL* y) {
        NoAVL* x = y->esquerdo;
        NoAVL* T2 = x->direito;

        x->direito = y;
        y->esquerdo = T2;

        atualizarAltura(y);
        atualizarAltura(x);

        return x;
    }

    NoAVL* rotacionarEsquerda(NoAVL* x) {
        NoAVL* y = x->direito;
        NoAVL* T2 = y->esquerdo;

        y->esquerdo = x;
        x->direito = T2;

        atualizarAltura(x);
        atualizarAltura(y);

        return y;
    }

    NoAVL* inserirRecursivo(NoAVL* no, string ip) {
        if (no == nullptr) {
            NoAVL* novo = new NoAVL();
            novo->inicializar(ip);
            return novo;
        }

        if (ip < no->dado->get_end()) {
            no->esquerdo = inserirRecursivo(no->esquerdo, ip);
        } 
        else if (ip > no->dado->get_end()) {
            no->direito = inserirRecursivo(no->direito, ip);
        } 
        else {
            no->dado->aumentar_ameaca();
            return no;
        }

        atualizarAltura(no);
        int fb = fatorBalanceamento(no);

        if (fb > 1 && ip < no->esquerdo->dado->get_end()) {
            return rotacionarDireita(no);
        }

        if (fb < -1 && ip > no->direito->dado->get_end()) {
            return rotacionarEsquerda(no);
        }

        if (fb > 1 && ip > no->esquerdo->dado->get_end()) {
            no->esquerdo = rotacionarEsquerda(no->esquerdo);
            return rotacionarDireita(no);
        }

        if (fb < -1 && ip < no->direito->dado->get_end()) {
            no->direito = rotacionarDireita(no->direito);
            return rotacionarEsquerda(no);
        }

        return no;
    }

    NoAVL* buscarRecursivo(NoAVL* no, string ip) {
        if (no == nullptr) {
            return nullptr;
        }
        
        if (ip == no->dado->get_end()) {
            return no;
        }
        
        if (ip < no->dado->get_end()) {
            return buscarRecursivo(no->esquerdo, ip);
        }
        
        return buscarRecursivo(no->direito, ip);
    }

    void emOrdem(NoAVL* no) {
        if (no == nullptr) {
            return;
        }
        
        emOrdem(no->esquerdo);
        
        cout << "IP: " << no->dado->get_end() << " | Ocorrencias: " << no->dado->get_ameaca() << "\n";
        
        emOrdem(no->direito);
    }

public:
    void inicializar() {
        raiz = nullptr;
    }

    void inserirIP(string ip) {
        raiz = inserirRecursivo(raiz, ip);
    }

    void buscarIP(string ip) {
        NoAVL* resultado = buscarRecursivo(raiz, ip);
        
        if (resultado != nullptr) {
            cout << "\n[!] ALERTA - IP ENCONTRADO [!]\n";
            cout << "IP: " << resultado->dado->get_end() << "\n";
            cout << "Ocorrencias no log: " << resultado->dado->get_ameaca() << " vezes.\n";
        } else {
            cout << "\n[OK] O IP " << ip << " nao consta nos logs.\n";
        }
    }

    void exibirLogCompleto() {
        cout << "\n=== RELATORIO GERAL DE IPs (AVL) ===\n";
        
        if (raiz == nullptr) {
            cout << "Log vazio.\n";
        } else {
            emOrdem(raiz);
        }
        
        cout << "====================================\n";
    }
};

#endif