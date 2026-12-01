#ifndef LINKEDSTACK_HPP
#define LINKEDSTACK_HPP

#include <iostream>
#include "Patient.hpp"

enum class ActionType {
    ARRIVAL,      // Registrar chegada
    RECLASSIFY,   // Reclassificar paciente
    DROPOUT       // Registrar desistência
};

struct Action {
    ActionType type;
    Patient patient;
};

struct NodeStack {
    Action action;
    NodeStack* next;
};

// Função: Pilha de ações, vai guardar o as ações realizadas quando:
//          um atendimento é registrado, quando é alterado o atendimento
//          e quando ocorrer um paciente desistir.
class LinkedStack {
    private:
        NodeStack* top;

    public:
        LinkedStack();
        LinkedStack(const LinkedStack& originStack);
        LinkedStack& operator=(const LinkedStack& originStack);
        ~LinkedStack();

        void push(const Action& action);
        Action pop();
        Action peek() const;
        bool isEmpty() const;
        void showCounterPatients() const;
    };

#endif