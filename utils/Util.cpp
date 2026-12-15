#include "../utils/Util.hpp"
#include <iostream>
#include <cstdlib>

using namespace std;

// Apaga o conteudo do termina de acordo com o sistema operacional
void Util::clear() {
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #else
        system("clear");
    #endif
}

// Pausa o terminal esperando o botão ENTER ser precionado
void Util::pause() {
    #if defined(_WIN32) || defined(_WIN64)
        cout << endl;
        system("pause");
    #else
        cout << " Pressione ENTER para continuar..." << endl;
        system("read -p '' var");
    #endif
}
