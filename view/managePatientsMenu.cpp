#include <iostream>
#include <cctype>

#include "utils/Util.hpp"

#include "enum/ActionType.hpp"
#include "model/Heap.hpp"
#include "model/DoublyLinkedList.hpp"
#include "model/LinkedStack.hpp"

using namespace std;

void managePatientsMenu(Heap& priorityQueue, LinkedStack& actions, DoublyLinkedList& dropoutsList, int currentTime) {
      int option;

      do {
            Util::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============   --- Relogio (min) ---"  << endl;
            cout << "| [1] Reclassificar paciente                         |     " << currentTime << endl;
            cout << "| [2] Registrar desistencia                          |   ---------------------" << endl;
            cout << "| [3] Desfazer ultima acao                           |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "============== Menu Gerenciar Pacientes ==============" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;
            Util::clearBuffer(option, -1);

            switch (option) {
                  case 1: {
                        if (priorityQueue.isEmpty()) {
                              cout << "Lista vazia" << endl;
                              Util::pause();
                              break;
                        }

                        int id;
                        bool existPatient = true;
                        Patient oldPatient;

                        do {
                              Util::clear();
                              if (!existPatient) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Paciente nao encontrado!          |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }
                              
                              cout << "=============== RECLASSIFICAR PACIENTE ===============" << endl;
                              cout << " [Pressione 0 para sair]\n\n";
                              cout << " - Informe uma senha: ";
                              cin >> id;

                              Util::clearBuffer(id, -1);
                              
                              if (id == 0) break;

                              existPatient = priorityQueue.contains(id);

                        } while (!existPatient);
                        
                        if (id == 0) break;

                        oldPatient = priorityQueue.get(id);
                        
                        int newPriority = 1;
                        do {
                              Util::clear();
                              if (newPriority < 1 || newPriority > 5) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    |  # Erro: Adicione um intervalo de 1 a 5!  |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n" << endl;
                              }

                              cout << "=============== RECLASSIFICAR PACIENTE ===============\n" << endl;
                              oldPatient.showSummary();
                              cout << "\n      --------- Niveis de Prioridade ---------" << endl;
                              cout << "      | [1] Emergencia     [2] Muito Urgente |" << endl;
                              cout << "      | [3] Urgente        [4] Pouco Urgente |" << endl;
                              cout << "      | [5] Nao Urgente    [0] Cancelar      |" << endl;
                              cout << "      ----------------------------------------" << endl;
                              cout << "======================================================" << endl;

                              cout << " - Prioridade: ";
                              cin >> newPriority;

                              Util::clearBuffer(newPriority, -1);
                              
                              if (newPriority == 0) break;

                        } while (newPriority < 1 || newPriority > 5);
                        
                        if (newPriority == 0) break;

                        try {
                              // 
                              oldPatient.setWaitTimePriority(currentTime);
                              oldPatient.setWaitTimeTotal(currentTime);

                              // Prepara objeto para realizar alterções
                              Patient updatePatient = oldPatient;

                              // Atualiza no objeto pos mudança de prioridade
                              updatePatient.reclassify(newPriority, currentTime);

                              // Remove da fila e adiciona novamente a fila
                              priorityQueue.removeById(id);
                              priorityQueue.insert(updatePatient);
                              
                              // Adiciona alteração na pilha de ações
                              actions.push({ActionType::RECLASSIFY, oldPatient});
                              
                              Util::clear();
                              cout << "========= Paciente Reclassificado com Sucesso =========" << endl;
                              cout << " > Senha: " << updatePatient.getId() << endl;
                              cout << " > Paciente: " << updatePatient.getName() << endl;
                              cout << " > Nova Prioridade: " << newPriority << endl;
                              cout << " # ANTIGA PRIORIDADE: " << oldPatient.getPriority() << endl;
                              cout << " # TEMPO DE ESPERA ANTERIOR: " << oldPatient.getWaitTimePriority() << " (min)" << endl;
                              cout << " # TEMPO DE ESPERA TOTAL: " << updatePatient.getWaitTimeTotal() << " (min)" << endl;
                              cout << "=======================================================" << endl << endl;
                              
                        } catch (const exception& e) {
                              cout << " Erro ao reclassificar: " << e.what() << endl;
                        }
                        Util::pause();
                        break;
                  }

                  case 2: {
                        if (priorityQueue.isEmpty()) {
                              cout << "Lista vazia" << endl;
                              Util::pause();
                              break;
                        }

                        int id;
                        bool existPatient = true;
                        
                        do {
                              Util::clear();
                              if (!existPatient) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Paciente nao encontrado!          |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }

                              cout << "=============== DESISTENCIA DE PACIENTE ==============" << endl;
                              cout << " [Pressione 0 para sair]\n\n";
                              cout << " - Informe uma senha: ";
                              cin >> id;

                              Util::clearBuffer(id, -1);

                              if (id == 0) break;

                              existPatient = priorityQueue.contains(id);

                        } while (!existPatient);
                              
                        if (id == 0) break;

                        Patient dropoutPatient = priorityQueue.get(id);
                        dropoutPatient.setWaitTimePriority(currentTime);
                        dropoutPatient.setWaitTimeTotal(currentTime);

                        char choice;
                        do {
                              Util::clear();
                              cout << "================= Paciente Desistente ================" << endl;
                              dropoutPatient.show();
                              cout << "======================================================";
                              
                              cout << "\n Deseja realizar essa operacao? (S/n): ";
                              cin >> choice;

                              Util::clearBuffer(choice);
                              choice = toupper(choice);

                        } while (choice != 'S' && choice != 'N');

                        if (choice == 'S') {
                              priorityQueue.removeById(id);
                              dropoutsList.insert(dropoutPatient);
                              actions.push({ActionType::DROPOUT, dropoutPatient});
                              cout << "\n # Desistencia registrada com sucesso!" << endl;
                              Util::pause();
                        }
                        break;
                  }

                  case 3: {
                        if (actions.isEmpty()) {
                              cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              cout << "    | # Erro: Nenhuma alteracao encontrada!     |" << endl;
                              cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              Util::pause();
                              break;
                        }

                        Action lastAction = actions.peek();
                        int id = lastAction.patient.getId();
                        
                        string reason;
                        if (lastAction.type == ActionType::ARRIVAL) {
                              reason = "Chegada do paciente registrada.";
                        } else if (lastAction.type == ActionType::RECLASSIFY) {
                              reason = "Paciente foi reclassificado.";
                        } else {
                              reason = "Paciente desistiu do atendimento.";
                        }

                        char choice;
                        do {
                              Util::clear();
                              cout << "================= DESFAZER ULTIMA ACAO ===============" << endl;
                              lastAction.patient.show();
                              cout << "======================================================" << endl;

                              cout << " - Motivo: " << reason << endl;

                              cout << "\n > Deseja realizar essa operacao? (S/n): ";
                              cin >> choice;

                              Util::clearBuffer(choice);
                              choice = toupper(choice);

                        } while (choice != 'S' && choice != 'N');

                        if (choice == 'N') break;

                        actions.pop();

                        try {
                              switch (lastAction.type) {
                                    case ActionType::ARRIVAL:
                                          if (priorityQueue.contains(id)) {
                                                priorityQueue.removeById(id);
                                                cout << "\n - Chegada do paciente #" << id << " desfeita com sucesso!" << endl;
                                          } else {
                                                cout << "\n - Nao foi possivel desfazer: paciente #" << id << " ja foi atendido ou removido." << endl;
                                          }
                                          break;

                                    case ActionType::RECLASSIFY:
                                          if (priorityQueue.contains(id)) {
                                                priorityQueue.removeById(id);
                                                priorityQueue.insert(lastAction.patient);
                                                cout << "\n - Reclassificacao do paciente #" << id << " desfeita (prioridade voltou para "
                                                      << lastAction.patient.getPriority() << ")." << endl;
                                          } else {
                                                cout << "\n - Nao foi possivel desfazer: paciente #" << id << " nao esta mais na fila." << endl;
                                          }
                                          break;

                                    case ActionType::DROPOUT: {
                                          Patient dropoutPatient = dropoutsList.removeById(id);
                                          
                                          // considera o tempo atual do relogio
                                          dropoutPatient.setWaitTimeTotal(currentTime);
                                          dropoutPatient.setWaitTimePriority(currentTime);

                                          priorityQueue.insert(dropoutPatient);
                                          cout << "\n - Desistencia do paciente #" << id << " desfeita! Ele voltou para a fila." << endl;
                                          break;
                                    }
                              }
                        } catch (const exception& e) {
                              cout << "\n # Erro ao desfazer: " << e.what() << endl;
                        }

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