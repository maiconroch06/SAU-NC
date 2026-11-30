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
      // Inicializar todos os dados aqui inclusive os dados pré-cadastrados
      Patient patient1("Maicon", 19, "Febril", 4);
      Patient patient2("Samuel", 23, "Gripe", 4);
      Patient patient3("Ana", 27, "Quebrou a perna", 1);
      Patient patient4("Maria", 72, "Dor intensa nas costas, costas travada", 2);
      Patient patient5("Jose", 33, "Fratura exposta", 1);
      Patient patient6("Miguel", 12, "Limpeza nos dentes", 5);
      Patient patient7("Cleber", 14, "Febre alta", 3);
      Patient patient8("Carlos", 36, "Prego no dedo", 2);
      Patient patient9("Fernanda", 29, "Enxaqueca forte com vomito", 3);
      Patient patient10("Joao", 65, "Dor forte no peito", 1);
      Patient patient11("Beatriz", 21, "Crise de asma", 2);
      Patient patient12("Lucas", 41, "Torcao no tornozelo", 4);
      Patient patient13("Lucia", 58, "Renovacao de receita", 5);
      Patient patient14("Rafael", 30, "Corte profundo na mao", 2);
      Patient patient15("Mariana", 25, "Dor de garganta leve", 5);

      Heap priorityList;
      priorityList.insert(patient1);
      priorityList.insert(patient2);
      priorityList.insert(patient3);
      priorityList.insert(patient4);
      priorityList.insert(patient5);
      priorityList.insert(patient6);
      priorityList.insert(patient7);
      priorityList.insert(patient8);
      priorityList.insert(patient9);
      priorityList.insert(patient10);
      priorityList.insert(patient11);
      priorityList.insert(patient12);
      priorityList.insert(patient13);
      priorityList.insert(patient14);
      priorityList.insert(patient15);

      LinkedQueue historicPatients;

      LinkedStack actions;

      DoublyLinkedList dropoutsList;
      
      //int currentTime = 0; // Relogio simulado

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
                        serviceMenu(priorityList, actions, historicPatients);
                  break;
                  
                  case 2:
                        managePatientsMenu(priorityList, actions, dropoutsList);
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