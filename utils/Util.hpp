#ifndef _UTIL_HPP_
#define _UTIL_HPP_

#include <iostream>
#include <limits>

using namespace std;

class Util {
public:
    // Apaga o conteudo do terminaç de acordo com o sistema operacional
    static void clear();

    // Pausa o terminal esperando o botão ENTER ser precionado
    static void pause();

    template <typename T>
    static void clearBuffer(T& value, T resetValue = T{}) {
        if (cin.fail() || cin.peek() != '\n') {
            cin.clear();
            value = resetValue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

#endif