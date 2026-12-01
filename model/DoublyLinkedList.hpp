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

        void insert(Patient& patient);             // Insere um novo objeto no início
        Patient removeById(int id);                // Remove objeto pelo valor chave
        Patient removeTop();
        
        int size() const;                          // Retorna o tamanho da pilha
        bool isEmpty() const;                      // Verifica se a pilha está vazia
        NodeList* getHead() const;                 // Retorna o head da pilha
        
        void showPatients() const;                 // Exibe todos os dados dos objetos da pilha
    };

#endif