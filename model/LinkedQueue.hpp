/*
#include "LinkedStack.hpp"

struct NodeQueue {
    Patient data;
    NodeQueue* next;
    LinkedStack orderChanges;     // pilha de alterações de um pedido
};

class LinkedQueue {
    private:
        NodeQueue* head;
        NodeQueue* tail;
        LinkedStack counterPatients;      // pilha de alterações de um pedido
    public:     
        NodeQueue* search(int id);
        void undoPatient(int id);
        void showPatients() const;          // exibe todos os pedidos da lista
        void removePatient(int id);      // remover pedido

*/



//Função: Histórico de pacientes atendidos, preservando a ordem de chamada.
// A pilha vai ficar aqui? Qual e aonde?

#ifndef _LINKED_QUEUE_
#define _LINKED_QUEUE_

#include <iostream>
#include "Patient.hpp"

struct NodeQueue {
    Patient patient;
    NodeQueue* next;
};

class LinkedQueue {
    private:
        NodeQueue* head;
        NodeQueue* tail;
        int quantity;                         // quantidade de pacientes na fila

    public:
        LinkedQueue();
        ~LinkedQueue();

        void enqueue(const Patient& patient); // insere um novo paciente no final da fila
        void dequeue();                       // remove o primeiro paciente da fila

        bool isEmpty() const;                 // verifica se a fila está vazia
        int size() const;                     // quantidade de pacientes na fila

        NodeQueue* getHead() const;           // permite percorrer a fila sem remover (relatório)
        void showPatients() const;            // exibe os pacientes na ordem de chamada
};

#endif