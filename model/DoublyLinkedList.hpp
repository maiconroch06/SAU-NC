#ifndef _DOUBLY_LINKED_LIST_
#define _DOUBLY_LINKED_LIST_

#include <iostream>
#include "Patient.hpp"

struct NodeList {
    Patient data;
    NodeList* next;
    NodeList* previous;
};

// Função: Cadastrar desistentes ou alertas de espera excedida
class DoublyLinkedList {
    private:
        NodeList* head;
        NodeList* tail;
        int quantity;
        
    public:
        DoublyLinkedList();
        ~DoublyLinkedList();

        void insert(Patient& patient);                  // insere um novo pedido inserido no início
        void insertEnd(Patient& patient);               // insere um pedido no final da lista
        void insertId(Patient& patient, int id);        // insere um pedido em uma posição específica da lista
        int removePatient(int id);                      // remove um pedido pelo número do pedido
        NodeList* search(int id) const;                 // busca um pedido pelo número do pedido
 
        NodeList* getHead() const;                 // 
        int size() const;                          // 
        bool isEmpty() const;                      // verifica se a lista está vazia
        
        void showPatients() const;                 // exibe todos os pedidos da lista

};

#endif