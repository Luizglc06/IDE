#ifndef REGISTRO_HPP
#define REGISTRO_HPP

#include <string>

using namespace std;

class Registro_IP {
private:
    string end_ip;
    int n_ameaca;

public:
    void inicializar(string end, int valor) {
        end_ip = end;
        n_ameaca = valor;
    }

    string get_end() { 
        return end_ip; 
    }
    
    int get_ameaca() { 
        return n_ameaca; 
    }
    
    void aumentar_ameaca() { 
        n_ameaca++; 
    }
};

#endif