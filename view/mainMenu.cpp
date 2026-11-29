#include <iostream>

#include "model/Patient.hpp"
#include "model/Heap.hpp"

#include "view/serviceMenu.hpp"
#include "view/managePatientsMenu.hpp"
#include "view/onCallMenu.hpp"

#include "utils/TerminalUtils.hpp"

using namespace std;

void mainMenu() {
      int option;
      //Inicializar todos os dados aqui inclusive os dados pré-cadastrados
      Patient patient1("Maicon", 19, "Febril", 4);
      Patient patient2("Samuel", 23, "Gripe", 4);
      Patient patient3("Ana", 27, "Quebrou a perna", 1);
      Patient patient4("Maria", 72, "Dor intesa nas costas, costas travada", 2);
      Patient patient5("Jose", 33, "Fatura exposta", 1);
      Patient patient6("Minguel", 12, "Limpeza nos dentes", 5);
      Patient patient7("Cleber", 14, "Febre alta", 3);
      Patient patient8("Carlos", 36, "Prego no dedo", 2);

      Heap heap;
      heap.insert(patient1);
      heap.insert(patient2);
      heap.insert(patient3);
      heap.insert(patient4);
      heap.insert(patient5);
      heap.insert(patient6);
      heap.insert(patient7);
      heap.insert(patient8);
      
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
                        serviceMenu(heap);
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