#include <iostream>

#include "utils/TerminalUtils.hpp"

using namespace std;

int onCallMenu() {
      int option;

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Avançar relogio                                |" << endl;
            cout << "| [2] Relatorio do plantao                           |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "==================== Menu Plantao ====================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            switch (option) {
                  case 1:
                        
                  break;
                  
                  case 2:

                  break;
                  
                  case 0:

                  break;

                  default:
                        cout << "\n################### OPCAO INVALIDA ###################";
                        TerminalUtils::pause();
                  break;
            }

      } while (option != 0);

      return 1;
      
}


/*
3 - Plantão
    1 - Avançar relógio
    2 - Relatório do plantão
    0 - Voltar
*/