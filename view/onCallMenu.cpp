#include <iostream>

#include "model/Patient.hpp"
#include "model/Heap.hpp"
#include "model/DoublyLinkedList.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"
#include "utils/TerminalUtils.hpp"

using namespace std;

void onCallMenu(Heap& priorityList, LinkedQueue& historicPatients, LinkedStack& actions, DoublyLinkedList& dropoutsList, int& currentTime) {
      int option;

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Avancar relogio                                |" << endl;
            cout << "| [2] Relatorio do plantao                           |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "==================== Menu Plantao ====================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;

            switch (option) {
                  case 1:

                        currentTime += 10;
                        // quando avançar deve fazer duas coisas:
                           // se o tempo execeu o tempo ideal do paciente, aumente o nivel de prioridade
                           // pilha de açoes fica zerada

                        
                  break;
                  
                  case 2: {
                        if (historicPatients.isEmpty() && priorityList.isEmpty() && dropoutsList.isEmpty()) {
                              cout << "Erro: Nenhum dado registrado no plantao!" << endl;
                              TerminalUtils::pause();
                              break;
                        }

                        int quantityServicesOutsideTime = 0;
                        int patientsServed = historicPatients.size();
                        int patientsWaiting = priorityList.size();
                        
                        // Conta desistentes percorrendo a DoublyLinkedList
                        // (Confirma no DoublyLinkedList.hpp se o ponteiro inicial se chama getHead())
                        int patientsDropouts = 0;
                        NodeList* nodeDrop = dropoutsList.getHead(); 
                        while (nodeDrop != nullptr) {
                              patientsDropouts++;
                              nodeDrop = nodeDrop->next;
                        }

                        int patientsRegistered = patientsServed + patientsDropouts + patientsWaiting;

                        double somPriority[6] = {0};
                        int countPriority[6] = {0};

                        NodeQueue* nodeQueue = historicPatients.getHead();
                        Patient patientMaxTime;
                        int maxWaitTime = -1;

                        while (nodeQueue != nullptr) {
                              Patient p = nodeQueue->patient;

                              // TODO: Confirma no Patient.hpp o getter da hora em que foi atendido (ex: p.getArrival()).
                              // Se ainda nao existir esse atributo no Patient, podes testar com: int waitTime = currentTime - p.getArrival();
                              int waitTime = p.getArrival() - p.getArrival();

                              // Verifica maior tempo de espera
                              if (waitTime > maxWaitTime) {
                                    maxWaitTime = waitTime;
                                    patientMaxTime = p;
                              }

                              // Limites recomendados pelo Protocolo de Manchester (em minutos)
                              int maxRecommended = 0;
                              switch (p.getPriority()) {
                                    case 1: maxRecommended = 0;   break; // Emergencia
                                    case 2: maxRecommended = 10;  break; // Muito Urgente
                                    case 3: maxRecommended = 60;  break; // Urgente
                                    case 4: maxRecommended = 120; break; // Pouco Urgente
                                    case 5: maxRecommended = 240; break; // Nao Urgente
                              }

                              if (waitTime > maxRecommended) {
                                    quantityServicesOutsideTime++;
                              }

                              int prio = p.getPriority();
                              if (prio >= 1 && prio <= 5) {
                                    somPriority[prio] += waitTime;
                                    countPriority[prio]++;
                              }

                              nodeQueue = nodeQueue->next;
                        }

                        // Calcula a media protegendo contra divisao por zero
                        double avgTimePriority1 = (countPriority[1] > 0) ? (somPriority[1] / countPriority[1]) : 0.0;
                        double avgTimePriority2 = (countPriority[2] > 0) ? (somPriority[2] / countPriority[2]) : 0.0;
                        double avgTimePriority3 = (countPriority[3] > 0) ? (somPriority[3] / countPriority[3]) : 0.0;
                        double avgTimePriority4 = (countPriority[4] > 0) ? (somPriority[4] / countPriority[4]) : 0.0;
                        double avgTimePriority5 = (countPriority[5] > 0) ? (somPriority[5] / countPriority[5]) : 0.0;

                        cout << "=-=-=-=-=-=-=-=-= RELATORIO GERAL =-=-=-=-=-=-=-=" << endl;

                        cout << " # Total de Pacientes" << endl;
                        cout << "   > Registrados: " << patientsRegistered << endl;
                        cout << "   > Atendidos: "   << patientsServed << endl;
                        cout << "   > Desistentes: " << patientsDropouts << endl;
                        cout << "   > Em aguardo: "  << patientsWaiting << endl;

                        cout << "\n # Tempo Medio de Espera" << endl;
                        cout << "   > [1] - Emergencia: "    << avgTimePriority1 << " min" << endl;
                        cout << "   > [2] - Muito Urgente: " << avgTimePriority2 << " min" << endl;
                        cout << "   > [3] - Urgente: "       << avgTimePriority3 << " min" << endl;
                        cout << "   > [4] - Pouco Urgente: " << avgTimePriority4 << " min" << endl;
                        cout << "   > [5] - Nao Urgente: "   << avgTimePriority5 << " min" << endl;

                        cout << "\n # Maior Tempo de Espera" << endl;
                        if (patientsServed > 0) {
                              cout << "   > Senha:  "          << patientMaxTime.getId() << endl;
                              cout << "   > Paciente:  "       << patientMaxTime.getName() << endl;
                              cout << "   > Tempo de Espera: " << maxWaitTime << " min" << endl;
                        } else {
                              cout << "   > Nenhum paciente atendido ainda." << endl;
                        }

                        cout << "\n # Atendimentos Fora do Tempo Ideal: " << quantityServicesOutsideTime << endl << endl;

                        cout << "============== LISTAGEM DE ATENDIDOS =============" << endl;
                        if (patientsServed > 0) {
                              historicPatients.showPatients(); // Metodo real da tua LinkedQueue
                        } else {
                              cout << "   Nenhum paciente atendido ate o momento." << endl;
                        }
                        cout << "=================================================" << endl;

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

/*
3 - Plantão
    1 - Avançar relógio
    2 - Relatório do plantão
    0 - Voltar
*/