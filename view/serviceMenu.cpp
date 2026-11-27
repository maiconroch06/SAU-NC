#include <iostream>

#include "utils/TerminalUtils.hpp"

using namespace std;

int serviceMenu() {
      int option;

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Registrar chegada                              |" << endl;
            cout << "| [2] Chamar proximo paciente                        |" << endl;
            cout << "| [3] Consultar proximo                              |" << endl;
            cout << "| [4] Listar fila de espera                          |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "================== Menu Atendimento ==================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            switch (option) {
                  case 1:
                        
                  break;
                  
                  case 2:

                  break;
                  
                  case 3:

                  break;

                  case 4:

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
1 - Atendimento
    1 - Registrar chegada
    2 - Chamar próximo paciente
    3 - Consultar próximo
    4 - Listar fila de espera
    0 - Voltar
*/