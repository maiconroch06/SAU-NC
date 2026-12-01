#include <iostream>

#include "model/Patient.hpp"
#include "model/Heap.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"
#include "model/DoublyLinkedList.hpp"

#include "serviceMenu.hpp"
#include "managePatientsMenu.hpp"
#include "onCallMenu.hpp"

#include "utils/TerminalUtils.hpp"

using namespace std;

void mainMenu() {
      int option;
      
      // Relogio simulado
      int currentTime = 0;

      // Inicializa todos os dados aqui, inclusive os dados pré-cadastrados (MOCK)
      Patient p1("Maicon", 19, "Febril", 4, currentTime);
      Patient p2("Samuel", 23, "Gripe", 4, currentTime);
      Patient p3("Ana", 27, "Quebrou a perna", 1, currentTime);
      Patient p4("Maria", 72, "Dor intensa nas costas, costas travada", 2, currentTime);
      Patient p5("Jose", 33, "Fratura exposta", 1, currentTime);
      Patient p6("Miguel", 12, "Limpeza nos dentes", 5, currentTime);
      Patient p7("Cleber", 14, "Febre alta", 3, currentTime);
      Patient p8("Carlos", 36, "Prego no dedo", 2, currentTime);
      Patient p9("Fernanda", 29, "Enxaqueca forte com vomito", 3, currentTime);
      Patient p10("Joao", 65, "Dor forte no peito", 1, currentTime);
      Patient p11("Beatriz", 21, "Crise de asma", 2, currentTime);
      Patient p12("Lucas", 41, "Torcao no tornozelo", 4, currentTime);
      Patient p13("Lucia", 58, "Renovacao de receita", 5, currentTime);
      Patient p14("Rafael", 30, "Corte profundo na mao", 2, currentTime);
      Patient p15("Mariana", 25, "Dor de garganta leve", 5, currentTime);

      Heap priorityList;
      priorityList.insert(p1);
      priorityList.insert(p2);
      priorityList.insert(p3);
      priorityList.insert(p4);
      priorityList.insert(p5);
      priorityList.insert(p6);
      priorityList.insert(p7);
      priorityList.insert(p8);
      priorityList.insert(p9);
      priorityList.insert(p10);
      priorityList.insert(p11);
      priorityList.insert(p12);
      priorityList.insert(p13);
      priorityList.insert(p14);
      priorityList.insert(p15);

      LinkedQueue historicPatients;

      LinkedStack actions;
      actions.push({ActionType::ARRIVAL, p2});
      actions.push({ActionType::ARRIVAL, p3});
      actions.push({ActionType::ARRIVAL, p4});
      actions.push({ActionType::ARRIVAL, p5});
      actions.push({ActionType::ARRIVAL, p6});
      actions.push({ActionType::ARRIVAL, p7});
      actions.push({ActionType::ARRIVAL, p8});
      actions.push({ActionType::ARRIVAL, p9});
      actions.push({ActionType::ARRIVAL, p10});
      actions.push({ActionType::ARRIVAL, p11});
      actions.push({ActionType::ARRIVAL, p12});
      actions.push({ActionType::ARRIVAL, p13});
      actions.push({ActionType::ARRIVAL, p14});
      actions.push({ActionType::ARRIVAL, p15});

      DoublyLinkedList dropoutsList;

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
                        TerminalUtils::pause();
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