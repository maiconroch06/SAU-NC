#include <iostream>

#include "model/Patient.hpp"
#include "model/LinkedQueue.hpp"
#include "utils/TerminalUtils.hpp"

using namespace std;

void onCallMenu(LinkedQueue& historicPatients, int& currentTime) {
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

                        
                  break;
                  
                  case 2:
                        // if (historicPatients.isEmpty()) {
                        //       cout << "Erro: Lista vazia!" << endl;
                        //       return;
                        // }

                        // LinkedQueue* copy = historicPatients.getHead();
                        // int pacientsRegistered = 0, patientsServed = 0, patientsDropouts = 0, patientsWaiting = 0;
                        // double avgTimePriority1, avgTimePriority2, avgTimePriority3, avgTimePriority4;
                        
                        // Logica que pega o head e percorre a lista em busca daquele que teve o maior tempo de espera
                        // Acho que nesse for tbm vai ter a contagem do 'quantityServicesOutsideTime'
                        // NodeQueue* nodeQueue = historicPatients.getHead();

                        
                        // O primeiro paciente se inicia como o primeiro
                        // Patient patientMaxTime = nodeQueue->patient.getArrival();
                        // while (nodeQueue != nullptr) {
                        //    if (nodeQueue->patient.getArrival() > patientMaxTime.getArrival()) {
                        //          patientMaxTime = nodeQueue->patient;
                        //    }
                        //    nodeQueue = nodeQueue->next;
                        // }
                        
                        // cout << "=-=-=-=-=-=-=-=-= RELATORIO GERAL =-=-=-=-=-=-=-=" << endl;

                        // ✓  Total de pacientes registrados, atendidos, desistentes e ainda aguardando; 
                        // cout << " # Total de Pacientes" << endl;
                        // cout << "   > Registrados: " << pacientsRegistered << endl;
                        // cout << "   > Atendidos: "   << patientsServed << endl;
                        // cout << "   > Desistentes: " << patientsDropouts << endl;
                        // cout << "   > Em aguardo: "  << patientsWaiting << endl;
                        
                        // ✓  Tempo médio de espera por classe de risco (considerando os atendidos); 
                        // cout << "\n # Tempo Medio de Espera" << endl;
                        // cout << "   > [1] - Emergencia: "    << avgTimePriority1 << endl;
                        // cout << "   > [2] - Muito Urgente: " << avgTimePriority2 << endl;
                        // cout << "   > [3] - Urgente: "       << avgTimePriority3 << endl;
                        // cout << "   > [4] - Pouco Urgente: " << avgTimePriority4 << endl;
                        // cout << "   > [5] - Nao Urgente: "   << avgTimePriority5 << endl;
                        
                        // ✓  Maior tempo de espera registrado e quem foi o paciente;
                        // cout << "\n # Maior Tempo de Espera" << endl;
                        // cout << "   > Senha:  "          << patientMaxTime.getId() << endl;
                        // cout << "   > Paciente:  "       << patientMaxTime.getName() << endl;
                        // cout << "   > Tempo de Espera: " << patientMaxTime.get ? () << endl;
                        
                        // ✓  Quantidade de pacientes atendidos fora do tempo máximo recomendado;
                        // cout << "\n # Atendimentos Fora do Tempo Ideal: " << quantityServicesOutsideTime << endl << endl;

                        // cout << "============== LISTAGEM DE PEDIDOS ==============" << endl;

                        // ✓  Lista de atendidos na ordem em que foram chamados
                        // historicPatients.show();

                        // cout << "=================================================" << endl;
                  break;
                  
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