/*
Função: Definir a ordem de antendimento de acordo com a prioridade do paciente.
*/

#ifndef _HEAP_
#define _HEAP_

#include <iostream>
#include "Patient.hpp"
#include "LinkedStack.hpp"

class Heap {
    private:
        NodeQueue* head;
        NodeQueue* tail;
        int quantatyPatients;             // contador de pedidos na fila
        
        LinkedStack counterPatients;      // pilha de alterações de um pedido

    public:
        
        // =-=-=-=-=-= Construtores =-=-=-=-=
        Heap();                  // Construtor vazio
        
        // =-=-=-=-=-= Metodos Heap =-=-=-=-=
        void enqueue(Patient& patient);       // insere um novo elemento no final da fila
        void dequeue();                       // remove o primeiro elemento da fila

        NodeQueue* search(int number);

        bool isEmpty() const;             // verifica se a fila está vazia
        int peek() const;                 // retorna o valor do primeiro elemento da fila sem removê-lo

        void undoPatient(int numberPatient);
        
        void showPatients() const;          // exibe todos os pedidos da lista
        void removePatient(int index);      // remover pedido

        int getQuantatyPatients() const;
        void setQuantatyPatients(int quantatyPatients);

        void carrinho(const vector<int>& quantatyItems);

        void preparePatient(DoublyLinkedList& historicList);

        ~Heap();

};

#endif