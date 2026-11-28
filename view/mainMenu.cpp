#include <iostream>

#include "view/serviceMenu.cpp"
#include "view/managePatientsMenu.cpp"
#include "view/onCallMenu.cpp"

#include "utils/TerminalUtils.hpp"

using namespace std;

int mainMenu() {
      int option;
      /*
      Inicializar todos os dados aqui inclusive os dados pré-cadastrados
      */

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Atendimento                                    |" << endl;
            cout << "| [2] Gerenciar Pacientes                            |" << endl;
            cout << "| [3] Plantao                                        |" << endl;
            cout << "| [0] Sair                                           |" << endl;
            cout << "=================== Menu Principal ===================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            switch (option) {
                  case 1:
                        serviceMenu();
                  break;
                  
                  case 2:
                        managePatientsMenu();
                  break;
                  
                  case 3:
                        onCallMenu();
                  break;

                  case 0:
                        cout << "\n # Finalizado sistema..." << endl << endl;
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
Menu principal
1 - Atendimento
      1 - Registrar chegada
      2 - Chamar próximo paciente
      3 - Consultar próximo
      4 - Listar fila de espera
      0 - Voltar
2 - Gerenciar pacientes
      1 - Reclassificar paciente
      2 - Registrar desistência
      3 - Desfazer última ação
      0 - Voltar
3 - Plantão
      1 - Avançar relógio
      2 - Relatório do plantão
      0 - Voltar
0 - Encerrar plantão (mostra o relatório final)
*/