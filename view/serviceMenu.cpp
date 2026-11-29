#include <iostream>
#include <exception>
#include <string>

#include "model/Heap.hpp"
#include "model/Patient.hpp"
#include "utils/TerminalUtils.hpp"

using namespace std;

void serviceMenu(Heap& heap) {
      int option;

      do {
            TerminalUtils::clear();
            cout << "============= SISTEMA DE EMERGENCIA (NC) =============" << endl;
            cout << "| [1] Registrar chegada                              |" << endl;
            cout << "| [2] Chamar proximo paciente                        |" << endl;
            cout << "| [3] Consultar proximo                              |" << endl;
            cout << "| [4] Listar fila de espera                          |" << endl;
            cout << "| [0] Voltar                                         |" << endl;
            cout << "================== Menu Atendimento ==================" << endl;
            cout << " > Escolha uma opcao: ";

            cin >> option;
            cin.ignore(1000, '\n'); // limpar o buffer do teclado (Enter que sobrou)

            switch (option) {
                  case 1: {
                        string name, complaint;
                        int age = 1, priority = 5;
                        
                        cout << "\n================== DADOS DO PACIENTE =================" << endl;
                        cout << " - Nome: ";
                        getline(cin, name);
                        
                        do {
                              if (age < 1 || age > 130) {
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                                    cout << "    | # Erro: Adicione um intervalo de 1 a 130! |" << endl;
                                    cout << "    =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                              }

                              cout << " - Idade: ";
                              cin >> age;

                              // Caso o usuario tenha digitado letra
                              if (cin.fail()) {
                                    cin.clear();             // limpa o erro
                                    cin.ignore(1000, '\n');  // joga fora o texto digitado
                                    age = 0;                 // valor invalido, para o laco repetir
                              }

                        } while (age < 1 || age > 130);

                        cin.ignore(1000, '\n'); // limpar o buffer do teclado (Enter que sobrou)

                        cout << " - Queixa: ";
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
                              cout << "      | [5] Nao Urgente                      |" << endl;
                              cout << "      ----------------------------------------" << endl;

                              cout << " - Prioridade: ";
                              cin >> priority;
                              
                              // Caso o usuario tenha digitado letra
                              if (cin.fail()) {
                                    cin.clear();             // limpa o erro
                                    cin.ignore(1000, '\n');  // joga fora o texto digitado
                                    priority = 0;            // valor invalido, para o laco repetir
                              }

                        } while (priority < 1 || priority > 5);

                        try {
                              TerminalUtils::clear();
                              
                              Patient patient(name, age, complaint, priority);
                              // Aqui o Paciente é adicionado na Heap
                              cout << "----------- Paciente Registrado com Sucesso ----------" << endl;
                              cout << " # Senha: " << patient.getId() << endl;
                              cout << " # Paciente: " << patient.getName() << endl;
                              cout << "------------------------------------------------------" << endl;
                              heap.insert(patient);

                        } catch (const exception& e) {
                              cout << " Erro: " << e.what() << endl;
                        }
                        TerminalUtils::pause();
                        break;
                  }
                  
                  case 2: {
                        char choice;
                        if (heap.isEmpty()) {
                              cout << "Lista vazia" << endl;                              
                              TerminalUtils::pause();
                              break;
                        }
                        
                        do {      
                              cout << " Tem certeza que quer realizasar essa operacao? (S/n)" << endl;
                              cin >> choice;
                        } while (choice != 'S' && choice != 'n');

                        if (choice == 'S') {
                              heap.removeTop().show();
                        }
                        TerminalUtils::pause();

                        break;
                  }
                        
                  case 3:
                        if (heap.isEmpty()) {
                              cout << "Lista vazia" << endl;                              
                              TerminalUtils::pause();
                              break;
                        }

                        heap.peek().show();
                        TerminalUtils::pause();

                  break;

                  case 4: {
                        if (heap.isEmpty()) {
                              cout << "Lista vazia" << endl;                              
                              TerminalUtils::pause();
                              break;
                        }

                        Heap copy = heap;
                        int i = 1;

                        cout << "================ FILA DE ESPERA (" << copy.size() << ") ================" << endl;
                        while (!copy.isEmpty()) {
                              cout << "\n [ " << i++ << "o da fila ]" << endl;
                              copy.removeTop().show();
                              cout << "----------------------------------------------------" << endl;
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


/*
1 - Atendimento
    1 - Registrar chegada
    2 - Chamar próximo paciente
    3 - Consultar próximo
    4 - Listar fila de espera
    0 - Voltar
*/