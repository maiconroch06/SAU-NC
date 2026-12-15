#include "../model/LinkedStack.hpp"
#include "../model/LinkedQueue.hpp"
#include "../model/DoublyLinkedList.hpp"

using namespace std;

// Construtor
LinkedQueue::LinkedQueue() {
    head = nullptr;
    tail = nullptr;
    quantity = 0;
}

// Destrutor
LinkedQueue::~LinkedQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

// insere um novo elemento no final da fila
void LinkedQueue::enqueue(const Patient& patient) {
    NodeQueue* newNode = new NodeQueue();

    newNode->patient = patient;
    newNode->next = nullptr;

    if (isEmpty()) {
        head = newNode;
    } else {
        tail->next = newNode;
    }
    tail = newNode;
    quantity++;
}

// remove o primeiro elemento da fila
void LinkedQueue::dequeue() {
    if (this->isEmpty()) {
        return;
    }

    NodeQueue* auxPtr = head;
    head = head->next;

    if (head == nullptr) {
        tail = nullptr;
    }

    delete auxPtr;
    quantity--;
}

// verifica se a fila está vazia
bool LinkedQueue::isEmpty() const {
    return head == nullptr;
}

// quantidade de pacientes na fila
int LinkedQueue::size() const {
    return quantity;
}

// permite percorrer a fila sem remover ninguem
NodeQueue* LinkedQueue::getHead() const {
    return head;
}

// exibe os pacientes na ordem em que foram chamados
void LinkedQueue::showPatients() const {
    NodeQueue* current = head;

    int i = 1;
    while (current != nullptr) {
        cout << " # " << i++ << endl;
        cout << "  - Senha: " << current->patient.getId() << endl;
        cout << "  - Paciente: " << current->patient.getName() << endl;
        if (current->next != nullptr) cout << "------------------------------------------------" << endl;
        current = current->next;
    }
}
