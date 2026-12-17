#ifndef __PATIENT_HPP_
#define __PATIENT_HPP_

#include <iostream>
#include <string>

using namespace std;

class Patient {
    private:
        int id;                 // Número sequencial único gerado pelo sistema (senha de atendimento)
        string name;            // Nome do paciente
        int age;                // Idade em anos
        string complaint;       // Queixa                               Descrição curta da queixa principal
        int priority;           // Prioridade                           Inteiro de 1 (vermelho) a 5 (azul)
        int arrival;            // Tempo de chegada                     Definido no momento da chegada o valor de currentTime
        int priorityChange;     // Momento da alteração de prioridade   Definido no momento em que altera a prioridade
        int waitTimePriority;   // Tempo de espera de prioridade        Instante onde a prioridade foi alterada em minutos
        int waitTimeTotal;      // Tempo de espera total                Instante de chegada, simulado desde o início do plantão independe da mudança de prioridade, também em minutos

    public:
        inline static int globalCounter = 0; // Contador global do id
    
        // =-=-=-=-=-= Construtores =-=-=-=-=
        Patient();                  // Construtor vazio
        Patient(const string& name, const int age, const string& complaint, const int priority, const int currentTime); // Construtor inicializador

        // =-=-=-=-= Outros Metodos =-=-=-=-=
        void show() const;
        void showSummary() const;
        void reclassify(int newPriority, int currentTime);

        // =-=-=-=-= Metodos Getters =-=-=-=-=
        int getId() const;
        string getName() const;
        int getAge() const;
        string getComplaint() const;
        int getPriority() const;
        int getArrival() const;
        int getPriorityChange() const;
        int getWaitTimePriority() const;
        int getWaitTimeTotal() const;

        // =-=-=-=-= Metodos Setters =-=-=-=-=
        void setName(const string& name);
        void setAge(int age);
        void setComplaint(const string& complaint);
        void setPriority(int priority);
        void setArrival(int arrival);
        void setPriorityChange(int arrival);
        void setWaitTimePriority(int currentPriorityTime);
        void setWaitTimeTotal(int currentTime);
};

#endif


/*
int         id          Número sequencial único gerado pelo sistema (senha de atendimento) 
string      nome        Nome do paciente 
int         idade       Idade em anos 
string      queixa      Descrição curta da queixa principal 
int         prioridade  Inteiro de 1 (vermelho) a 5 (azul) 
int(min?)   chegada     Instante de chegada, em minutos simulados desde o início do plantão
*/

// Vetor/Lista dinanico(a) - <vector>
// front(): Returns the value of the first element in the list.
// back(): Returns the value of the last element in the list.
// push_front(x): Adds a new element ‘x’ at the beginning of the list.
// push_back(x): Adds a new element ‘x’ at the end of the list.
// pop_front(): Removes the first element of the list, and reduces the size of the list by 1.
// pop_back(): Removes the last element of the list, and reduces the size of the list by 1.