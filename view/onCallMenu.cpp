#include <iostream>

#include "utils/Util.hpp"

#include "enum/ActionType.hpp"
#include "model/Patient.hpp"
#include "model/Heap.hpp"
#include "model/DoublyLinkedList.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"

using namespace std;

void onCallMenu(Heap& priorityList, LinkedStack& actions, LinkedQueue& historicPatients, DoublyLinkedList& dropoutsList, int& currentTime) {
      int option;

      do {
            Util::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Avancar relogio                                |" << endl;
            cout << "| [2] Relatorio do plantao                           |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "==================== Menu Plantao ====================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;
            if (cin.fail()) {
                  cin.clear();
                  option = -1;
            }
            cin.ignore(1000, '\n');

            switch (option) {
                  case 1: {
                        int optionTime = 0;
                        do {
                              Util::clear();
                              if (optionTime < 0) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Adicione um intervalo maior que 0!|" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }
                              
                              cout << "================ AVANCAR TEMPO PLANTAO ===============" << endl;
                              cout << " [Pressione 0 para sair]\n\n";
                              cout << " > Avance o tempo (min): ";
                              cin >> optionTime;

                              // Caso o usuario tenha digitado letra
                              if (cin.fail()) {
                                    cin.clear();             // limpa o erro
                                    cin.ignore(1000, '\n');  // joga fora o texto digitado
                                    optionTime = -1;         // valor invalido, para o laco repetir
                              }

                        } while (optionTime < 0);

                        // Cancela o avanço de tempo
                        if (optionTime == 0) break;

                        // Avança o tempo
                        currentTime += optionTime;

                        // Esvazia a pilha de acoes ao avancar o relogio
                        while (!actions.isEmpty()) {
                              actions.pop();
                        }

                        // Retira os pacientes da Heap para atualizar o tempo de espera e a prioridade
                        LinkedQueue auxQueue;
                        while (!priorityList.isEmpty()) {
                              Patient patient = priorityList.removeTop();

                              // Atualiza o tempo de espera atual do paciente
                              int currentWait = currentTime - patient.getArrival();
                              patient.setWaitTime(currentWait);

                              // Limites recomendados
                              while (patient.getPriority() > 2) {
                                    int maxIdealTime = 0;
                                    switch (patient.getPriority()) {
                                          case 2: maxIdealTime = 10;  break;
                                          case 3: maxIdealTime = 60;  break;
                                          case 4: maxIdealTime = 120; break;
                                          case 5: maxIdealTime = 240; break;
                                    }
                                    // Se excedeu o tempo ideal do Paciente e ainda nao e Emergencia, aumenta a gravidade
                                    if (currentWait > maxIdealTime) {
                                          patient.setPriority(patient.getPriority() - 1);
                                    } else {
                                          break;
                                    }
                              }

                              auxQueue.enqueue(patient);
                        }

                        // Reinsere todos os pacientes na Heap (reorganizando automaticamente)
                        while (!auxQueue.isEmpty()) {
                              Patient p = auxQueue.getHead()->patient;
                              auxQueue.dequeue();
                              priorityList.insert(p);
                        }

                        cout << "\n # Relogio avancado em +" << optionTime << " minutos! (Tempo atual: " << currentTime << " min)" << endl;
                        cout << " # Prioridades atualizadas e pilha de acoes limpo." << endl;
                        Util::pause();
                        break;
                  }
                  
                  case 2: {
                        if (historicPatients.isEmpty() && priorityList.isEmpty() && dropoutsList.isEmpty()) {
                              cout << " # Nenhum dado registrado no plantao!" << endl;
                              Util::pause();
                              break;
                        }

                        // Qtd de atendimentos que ultrapassou o tempo ideal
                        int quantityServicesOutsideTime = 0;

                        // Qtd de Pacientes atendidos
                        int patientsServed = historicPatients.size();
                        
                        // Qtd de Pacientes em espera
                        int patientsWaiting = priorityList.size();
                        
                        // Qtd de Pacientes desistentes
                        int patientsDropouts = dropoutsList.size();
                        
                        // Qtd de Pacientes registrados
                        int patientsRegistered = patientsServed + patientsDropouts + patientsWaiting;

                        double somPriority[5] = {0};
                        int countPriority[5] = {0};

                        NodeQueue* nodeQueue = historicPatients.getHead();
                        // Paciente com maior tempo de espera
                        Patient patientMaxTime;
                        int maxWaitTime = -1;

                        while (nodeQueue != nullptr) {
                              Patient patient = nodeQueue->patient;
                              int waitTime = patient.getWaitTime();

                              // Verifica maior tempo de espera
                              if (waitTime > maxWaitTime) {
                                    maxWaitTime = waitTime;
                                    patientMaxTime = patient;
                              }

                              // Limites recomendados
                              int maxRecommended = 0;
                              switch (patient.getPriority()) {
                                    case 1: maxRecommended = 0;   break;   // Emergencia
                                    case 2: maxRecommended = 10;  break;   // Muito Urgente
                                    case 3: maxRecommended = 60;  break;   // Urgente
                                    case 4: maxRecommended = 120; break;   // Pouco Urgente
                                    case 5: maxRecommended = 240; break;   // Nao Urgente
                              }

                              // Contagem dos atendimentos que ultrapassou o tempo ideal
                              if (waitTime > maxRecommended) {
                                    quantityServicesOutsideTime++;
                              }

                              // 
                              int priority = patient.getPriority() - 1;
                              if (priority >= 0 && priority <= 4) {
                                    somPriority[priority] += waitTime;
                                    countPriority[priority]++;
                              }

                              nodeQueue = nodeQueue->next;
                        }

                        // Calcula a media de tempo de cada prioridade
                        double avgTimesPrioritys[5];
                        for (int i = 0; i < 5; i++) {
                              avgTimesPrioritys[i] = (countPriority[i] > 0) ? (somPriority[i] / countPriority[i]) : 0.0;
                        }

                        Util::clear();
                        cout << "=-=-=-=-=-=-=-=-= RELATORIO GERAL =-=-=-=-=-=-=-=" << endl;
                        
                        cout << "\n # Total de Pacientes" << endl;
                        cout << "   > Registrados: " << patientsRegistered << endl;
                        cout << "   > Atendidos: "   << patientsServed << endl;
                        cout << "   > Desistentes: " << patientsDropouts << endl;
                        cout << "   > Em aguardo: "  << patientsWaiting << endl;
                        
                        cout << "\n-------------------------------------------------" << endl;
                        
                        cout << "\n # Tempo Medio de Espera" << endl;
                        cout << "   > [1] - Emergencia: "    << avgTimesPrioritys[0] << " min" << endl;
                        cout << "   > [2] - Muito Urgente: " << avgTimesPrioritys[1] << " min" << endl;
                        cout << "   > [3] - Urgente: "       << avgTimesPrioritys[2] << " min" << endl;
                        cout << "   > [4] - Pouco Urgente: " << avgTimesPrioritys[3] << " min" << endl;
                        cout << "   > [5] - Nao Urgente: "   << avgTimesPrioritys[4] << " min" << endl;
                        
                        cout << "\n-------------------------------------------------" << endl;
                        
                        cout << "\n # Maior Tempo de Espera" << endl;
                        if (patientsServed > 0) {
                              cout << "   - Senha:  "          << patientMaxTime.getId() << endl;
                              cout << "   - Paciente:  "       << patientMaxTime.getName() << endl;
                              cout << "   - Tempo de Espera: " << maxWaitTime << " min" << endl;
                        } else {
                              cout << "   # Nenhum paciente atendido ainda." << endl;
                        }

                        cout << "\n-------------------------------------------------" << endl;

                        cout << "\n - Atendimentos Fora do Tempo Ideal: " << quantityServicesOutsideTime << endl << endl;

                        cout << "============== LISTAGEM DE ATENDIDOS =============" << endl;
                        if (patientsServed > 0) {
                              historicPatients.showPatients();
                        } else {
                              cout << " # Nenhum paciente atendido ate o momento." << endl;
                        }
                        cout << "=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                        cout << "=================================================" << endl;

                        Util::pause();
                        break;
                  }
                  
                  case 0: break;

                  default:
                        cout << "\n################### OPCAO INVALIDA ###################";
                        Util::pause();
                  break;
            }

      } while (option != 0);
      
}

/*
3 - Plantão
    1 - Avançar relógio
    2 - Relatório do plantão
    0 - Voltar
*/