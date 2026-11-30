#include "../model/LinkedStack.hpp"

using namespace std;

LinkedStack::LinkedStack() {
    top = nullptr;
}

LinkedStack::LinkedStack(const LinkedStack& originStack) {
    top = nullptr;

    if (originStack.top != nullptr) {
        NodeStack* currentOther = originStack.top;
        NodeStack* lastInserted = nullptr;

        while (currentOther != nullptr) {
            NodeStack* newNode = new NodeStack();
            newNode->action = currentOther->action;
            newNode->next = nullptr;

            if (top == nullptr) {
                top = newNode;
            } else {
                lastInserted->next = newNode;
            }
            lastInserted = newNode;
            currentOther = currentOther->next;
        }
    }
}

LinkedStack& LinkedStack::operator=(const LinkedStack& originStack) {
    if (this == &originStack) {
        return *this;
    }

    while (top != nullptr) {
        NodeStack* nextNode = top->next;
        delete top;
        top = nextNode;
    }

    if (originStack.top != nullptr) {
        NodeStack* currentOther = originStack.top;
        NodeStack* lastInserted = nullptr;

        while (currentOther != nullptr) {
            NodeStack* newNode = new NodeStack();
            newNode->action = currentOther->action;
            newNode->next = nullptr;

            if (top == nullptr) {
                top = newNode;
            } else {
                lastInserted->next = newNode;
            }
            lastInserted = newNode;
            currentOther = currentOther->next;
        }
    }

    return *this;
}

LinkedStack::~LinkedStack() {
    while (!isEmpty()) {
        pop();
    }
}

void LinkedStack::push(const Action& action) {
    NodeStack* newNode = new NodeStack();
    newNode->action = action;
    newNode->next = top;
    top = newNode;
}

Action LinkedStack::pop() {
    if (isEmpty()) {
        cerr << " # Erro: Pilha vazia!" << endl;
        return {ActionType::ARRIVAL, Patient()};
    }

    NodeStack* nodeRemove = top;
    Action actionRemove = nodeRemove->action;
    top = top->next;
    delete nodeRemove;

    return actionRemove;
}

Action LinkedStack::peek() const {
    if (isEmpty()) {
        cerr << " # Erro: Pilha vazia!" << endl;
        return {ActionType::ARRIVAL, Patient()};
    }

    return top->action;
}

bool LinkedStack::isEmpty() const {
    return top == nullptr;
}

void LinkedStack::showCounterPatients() const {
    NodeStack* current = top;

    while (current != nullptr) {
        cout << "    Senha: " << current->action.patient.getId() << endl;
        cout << "      Paciente: " << current->action.patient.getName() << endl;
        if (current->next != nullptr) cout << "------------------------------------------------" << endl;
        current = current->next;
    }
}