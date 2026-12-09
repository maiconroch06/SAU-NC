#include <iostream>
#include <exception>
#include <string>
#include <cctype>

#include "utils/Util.hpp"

#include "enum/ActionType.hpp"
#include "model/Heap.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"
#include "model/Patient.hpp"

using namespace std;

void serviceMenu(Heap& priorityQueue, LinkedStack& actions, LinkedQueue& historicPatients, int currentTime) {
      int option;

      do {
            Util::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Registrar chegada                              |" << endl;
            cout << "| [2] Chamar proximo paciente                        |" << endl;
            cout << "| [3] Consultar proximo                              |" << endl;
            cout << "| [4] Listar fila de espera                          |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "================== Menu Atendimento ==================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            if (cin.fail()) {
                  cin.clear();
                  option = -1;
            }
            cin.ignore(1000, '\n');

            switch (option) {
                  case 1: {
                        string name, complaint;
                        int age = 1, priority = 5;
                        
                        Util::clear();
                        cout << "================== DADOS DO PACIENTE =================" << endl;
                        cout << " > Nome: ";
                        getline(cin, name);
                        
                        do {
                              if (age < 1 || age > 130) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Adicione um intervalo de 1 a 130! |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }

                              cout << " > Idade: ";
                              cin >> age;

                              // Caso o usuario tenha digitado letra
                              if (cin.fail()) {
                                    cin.clear();             // limpa o erro
                                    cin.ignore(1000, '\n');  // joga fora o texto digitado
                                    age = 0;                 // valor invalido, para o laco repetir
                              }

                        } while (age < 1 || age > 130);

                        cin.ignore(1000, '\n'); // limpar o buffer do teclado (Enter que sobrou)

                        cout << " > Queixa: ";
                        getline(cin, complaint);
                        
                        do {
                              if (priority < 1 || priority > 5) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    |  # Erro: Adicione um intervalo de 1 a 5!  |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }

                              cout << "      --------- Niveis de Prioridade ---------" << endl;
                              cout << "      | [1] Emergencia     [2] Muito Urgente |" << endl;
                              cout << "      | [3] Urgente        [4] Pouco Urgente |" << endl;
                              cout << "      | [5] Nao Urgente    [0] Cancelar      |" << endl;
                              cout << "      ----------------------------------------" << endl;

                              cout << " - Prioridade: ";
                              cin >> priority;
                              
                              // Caso o usuario tenha digitado letra
                              if (cin.fail()) {
                                    cin.clear();             // limpa o erro
                                    cin.ignore(1000, '\n');  // joga fora o texto digitado
                                    priority = -1;           // valor invalido, para o laco repetir
                              }
                              
                              if (priority == 0) break;

                        } while (priority < 1 || priority > 5);

                        if (priority == 0) break;

                        try {
                              Patient newPatient(name, age, complaint, priority, currentTime);
                              priorityQueue.insert(newPatient);
                              actions.push({ActionType::ARRIVAL, newPatient});
                              
                              Util::clear();
                              cout << "=========== Paciente Registrado com Sucesso ==========" << endl;
                              newPatient.show();
                              cout << "======================================================";

                        } catch (const exception& e) {
                              cout << " # Erro: " << e.what() << endl;
                        }
                        Util::pause();
                        break;
                  }
                  
                  case 2: {
                        if (priorityQueue.isEmpty()) {
                              cout << " # Nenhum atendimento foi realizado no momento." << endl;                              
                              Util::pause();
                              break;
                        }
                        
                        Patient patient = priorityQueue.peek();
                        
                        char choice;
                        do {
                              Util::clear();
                              cout << "================== Proximo Paciente ==================" << endl;
                              patient.show();
                              cout << "======================================================" << endl;

                              cout << "\n > Deseja prosseguir com esta operacao? (S/n): ";
                              cin >> choice;
                              
                              cin.ignore(1000, '\n');
                              choice = toupper(choice);

                        } while (choice != 'S' && choice != 'N');

                        if (choice == 'S') {
                              patient = priorityQueue.removeTop();
                              patient.setWaitTime(currentTime - patient.getArrival());
                              
                              historicPatients.enqueue(patient);

                              cout << "\n # Paciente chamado para atendimento!" << endl;
                              Util::pause();
                        }
                        break;
                  }
                        
                  case 3:
                        if (priorityQueue.isEmpty()) {
                              cout << " # Nenhum atendimento foi realizado no momento." << endl;                              
                              Util::pause();
                              break;
                        }
                        
                        Util::clear();
                        cout << "=================== PROXIMO PACIENTE ===================" << endl;
                        priorityQueue.peek().show();
                        cout << "========================================================" << endl;
                        Util::pause();

                  break;

                  case 4: {
                        if (priorityQueue.isEmpty()) {
                              cout << " # Nenhum atendimento foi realizado no momento." << endl;                              
                              Util::pause();
                              break;
                        }

                        Heap copy = priorityQueue;
                        int quantityPatients = copy.size();
                        int i = 1;

                        Util::clear();
                        cout << "\n=================== FILA DE ESPERA ===================";
                        while (!copy.isEmpty()) {
                              Patient p = copy.removeTop();
                              
                              cout << "\n # " << i++ << " da fila" << endl;
                              p.show();
                              cout << "------------------------------------------------------";
                        }
                        cout << "\n - Tempo Atual e Plantao: " << currentTime << endl;
                        cout << " - Total de Pacientes na Fila: " << quantityPatients << endl;
                        cout << "======================================================" << endl;
                        Util::pause();
                        break;
                  }

                  case 0: break;

                  default:
                        cout << "\n################### OPCAO INVALIDA ###################\n";
                        Util::pause();
                  break;
            }

      } while (option != 0);
      
}


/*
1 - Atendimento
    1 - Registrar chegada
    2 - Chamar próximo paciente
    3 - Consultar próximo
    4 - Listar fila de espera
    0 - Voltar
*/