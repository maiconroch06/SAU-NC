#ifndef _UTIL_HPP_
#define _UTIL_HPP_

class Util {
public:
    // Apaga o conteudo do terminaç de acordo com o sistema operacional
    static void clear();

    // Pausa o terminal esperando o botão ENTER ser precionado
    static void pause();
};

#endif