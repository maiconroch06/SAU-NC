#include <iostream>
#include <cctype>

#include "model/Heap.hpp"
#include "model/DoublyLinkedList.hpp"
#include "model/LinkedStack.hpp"
#include "utils/TerminalUtils.hpp"

using namespace std;

void managePatientsMenu(Heap& priorityQueue, LinkedStack& actions, DoublyLinkedList& dropoutsList) {
      int option;

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Reclassificar paciente                         |" << endl;
            cout << "| [2] Registrar desistencia                          |" << endl;
            cout << "| [3] Desfazer ultima acao                           |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "============== Menu Gerenciar Pacientes ==============" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            if (cin.fail()) {
                  cin.clear();
                  cin.ignore(1000, '\n');
                  option = -1;
            }

            switch (option) {
                  case 1: {
                        if (priorityQueue.isEmpty()) {
                              cout << "Lista vazia" << endl;
                              TerminalUtils::pause();
                              break;
                        }

                        int id;
                        bool existPatient = false;

                        TerminalUtils::clear();
                        cout << "=============== RECLASSIFICAR PACIENTE ===============" << endl;
                        do {
                              cout << " - Informe uma senha: ";
                              cin >> id;

                              if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(1000, '\n');
                                    id = 0;
                              }

                              existPatient = priorityQueue.contains(id);

                              if (!existPatient) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Paciente nao encontrado!          |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    TerminalUtils::pause();
                              }

                        } while (!existPatient);

                        int newPriority = 1;
                        do {
                              if (newPriority < 1 || newPriority > 5) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    |  # Erro: Adicione um intervalo de 1 a 5!  |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }

                              cout << "      --------- Niveis de Prioridade ---------" << endl;
                              cout << "      | [1] Emergencia     [2] Muito Urgente |" << endl;
                              cout << "      | [3] Urgente        [4] Pouco Urgente |" << endl;
                              cout << "      | [5] Nao Urgente                      |" << endl;
                              cout << "      ----------------------------------------" << endl;

                              cout << " - Prioridade: ";
                              cin >> newPriority;

                              if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(1000, '\n');
                                    newPriority = 0;
                              }

                        } while (newPriority < 1 || newPriority > 5);

                        try {
                              Patient oldPatient = priorityQueue.get(id);
                              actions.push({ActionType::RECLASSIFY, oldPatient});
                              priorityQueue.changePriority(id, newPriority);
                              
                              TerminalUtils::clear();
                              cout << "--------- Paciente Reclassificado com Sucesso --------" << endl;
                              cout << " # Senha: " << oldPatient.getId() << endl;
                              cout << " # Paciente: " << oldPatient.getName() << endl;
                              cout << " # Nova Prioridade: " << newPriority << endl;
                              cout << " # Antiga Prioridade: " << oldPatient.getPriority() << endl;
                              cout << "------------------------------------------------------";

                        } catch (const exception& e) {
                              cout << " Erro ao reclassificar: " << e.what() << endl;
                        }
                        TerminalUtils::pause();
                        break;
                  }

                  case 2: {
                        if (priorityQueue.isEmpty()) {
                              cout << "Lista vazia" << endl;
                              TerminalUtils::pause();
                              break;
                        }

                        int id;
                        bool existPatient = false;
                        
                        TerminalUtils::clear();
                        cout << "=============== DESISTENCIA DE PACIENTE ==============" << endl;
                        do {
                              cout << " [Pressione 0 para sair]\n";
                              cout << " - Informe uma senha: ";
                              cin >> id;

                              if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(1000, '\n');
                                    id = -1; // valor invalido diferente de 0
                              }

                              if (id == 0) break;

                              existPatient = priorityQueue.contains(id);

                              if (!existPatient) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Paciente nao encontrado!          |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    TerminalUtils::pause();
                              }

                        } while (!existPatient);

                        if (id == 0) break;

                        char choice;
                        do {
                              cout << "\n Deseja realizar essa operacao? (S/n): ";
                              cin >> choice;
                              choice = toupper(choice);
                        } while (choice != 'S' && choice != 'N');

                        if (choice == 'S') {
                              Patient dropoutPatient = priorityQueue.removeById(id);
                              dropoutPatient.show();
                              dropoutsList.insert(dropoutPatient);
                              actions.push({ActionType::DROPOUT, dropoutPatient});
                              TerminalUtils::pause();
                        }
                        break;
                  }

                  case 3: {
                        if (actions.isEmpty()) {
                              cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              cout << "    | # Erro: Nenhuma alteracao encontrada!     |" << endl;
                              cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              TerminalUtils::pause();
                              break;
                        }

                        Action lastAction = actions.pop();
                        int id = lastAction.patient.getId();

                        try {
                              switch (lastAction.type) {
                                    case ActionType::ARRIVAL:
                                          if (priorityQueue.contains(id)) {
                                                priorityQueue.removeById(id);
                                                cout << "\n > Chegada do paciente #" << id << " desfeita com sucesso!" << endl;
                                          } else {
                                                cout << "\n > Nao foi possivel desfazer: paciente #" << id << " ja foi atendido ou removido." << endl;
                                          }
                                          break;

                                    case ActionType::RECLASSIFY:
                                          if (priorityQueue.contains(id)) {
                                                priorityQueue.changePriority(id, lastAction.patient.getPriority());
                                                cout << "\n > Reclassificacao do paciente #" << id << " desfeita (prioridade voltou para "
                                                      << lastAction.patient.getPriority() << ")." << endl;
                                          } else {
                                                cout << "\n > Nao foi possivel desfazer: paciente #" << id << " nao esta mais na fila." << endl;
                                          }
                                          break;

                                    case ActionType::DROPOUT:
                                          dropoutsList.removePatient(id);
                                          priorityQueue.insert(lastAction.patient);
                                          cout << "\n > Desistencia do paciente #" << id << " desfeita! Ele voltou para a fila." << endl;
                                          break;
                              }
                        } catch (const exception& e) {
                              cout << "\n Erro ao desfazer: " << e.what() << endl;
                        }

                        TerminalUtils::pause();
                        break;
                  }

                  case 0:
                        break;

                  default:
                        cout << "\n################### OPCAO INVALIDA ###################";
                        TerminalUtils::pause();
                        break;
            }

      } while (option != 0);
}