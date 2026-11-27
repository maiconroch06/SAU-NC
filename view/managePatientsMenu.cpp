#include <iostream>

#include "utils/TerminalUtils.hpp"

using namespace std;

int managePatientsMenu() {
      int option;

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Reclassificar paciente                         |" << endl;
            cout << "| [2] Registrar desistência                          |" << endl;
            cout << "| [3] Desfazer ultima ação                           |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "============== Menu Gerenciar Pacientes ==============" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            switch (option) {
                  case 1:
                        
                  break;
                  
                  case 2:

                  break;
                  
                  case 3:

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
2 - Gerenciar pacientes
    1 - Reclassificar paciente
    2 - Registrar desistência
    3 - Desfazer última ação
    0 - Voltar
*/