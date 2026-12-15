#include <iostream>

#include "utils/Util.hpp"
#include "utils/Data.hpp"

#include "model/Patient.hpp"
#include "model/Heap.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"
#include "model/DoublyLinkedList.hpp"

#include "serviceMenu.hpp"
#include "managePatientsMenu.hpp"
#include "onCallMenu.hpp"

using namespace std;

void mainMenu() {
      int option;
      
      // Relogio simulado
      int currentTime = 0;

      Heap priorityList;
      LinkedStack actions;
      LinkedQueue historicPatients;
      DoublyLinkedList dropoutsList;    
      
      loadData(priorityList, actions, currentTime);

      do {
            Util::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============   --- Relogio (min) ---" << endl;
            cout << "| [1] Atendimento                                    |     " << currentTime << endl;
            cout << "| [2] Gerenciar Pacientes                            |   ---------------------" << endl;
            cout << "| [3] Plantao                                        |" << endl;
            cout << "| [0] Sair                                           |" << endl;
            cout << "=================== Menu Principal ===================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            switch (option) {
                  case 1:
                        serviceMenu(priorityList, actions, historicPatients, currentTime);
                  break;
                  
                  case 2:
                        managePatientsMenu(priorityList, actions, dropoutsList, currentTime);
                  break;
                  
                  case 3:
                        onCallMenu(priorityList, actions, historicPatients, dropoutsList, currentTime);
                  break;

                  case 0:
                        cout << "\n # Finalizado sistema..." << endl << endl;
                  break;

                  default:
                        cout << "\n################### OPCAO INVALIDA ###################";
                        Util::pause();
                  break;
            }

      } while (option != 0);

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