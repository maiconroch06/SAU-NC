#include "../model/LinkedStack.hpp"
#include "../model/LinkedQueue.hpp"
#include "../model/DoublyLinkedList.hpp"
#include "../utils/TerminalUtils.hpp"

using namespace std;

// Construtor
LinkedQueue::LinkedQueue() {
    head = nullptr;
    tail = nullptr;
    quantity = 0;
    //counterPatients = LinkedStack();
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

    while (current != nullptr) {
        cout << "    Senha: " << current->patient.getId() << endl;
        cout << "      Paciente: " << current->patient.getName() << endl;
        if (current->next != nullptr) cout << "------------------------------------------------" << endl;
        current = current->next;
    }
}


/*
NodeQueue* LinkedQueue::search(int id) {
    if (this->isEmpty()) {
        //cerr << " # Erro: Pedido não encontrado!" << endl;
        return nullptr;
    }

    NodeQueue* node = head;
    while (node != nullptr && node->patient.getId() != id) {
        node = node->next;
    }

    if (node == nullptr) {
        //cerr << " # Erro: Pedido nao encontrado!" << endl;
        return nullptr;
    }

    //node->patient.showPatient();
    return node;
}
// Desfazer uma alteração do pedido
void LinkedQueue::undoPatient(int idPatient) {
    if (this->isEmpty()) {
        //cerr << " # Lista Vazia! #" << endl;
        return;
    }

    // Busca o nó na fila
    NodeQueue* node = this->search(idPatient);

    // Validação de ponteiro nulo
    if (node == nullptr) {
        //cerr << "\n # Erro: Pedido nao encontrado! #" << endl;
        return;
    }

    // Verifica se 
    if (node->patientChanges.isEmpty()) {
        //cerr << " Operacao cancelada! Nenhuma alteracao do pedido encontrada.";
        return;
    }

    node->patient = node->patientChanges.pop();
    cout << "\n> Ultima alteracao desfeita com sucesso!" << endl;
    TerminalUtils::pause();
}




void LinkedQueue::removePatient(int index) {
    if (isEmpty()) {
        //cerr << "\n # Erro: Fila vazia!" << endl;
        return;
    }

    NodeQueue* current = head;
    NodeQueue* previous = nullptr;

    while (current != nullptr && current->patient.getId() != index) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        //cerr << "\n # Erro: Pedido nao encontrado!" << endl;
        return;
    }

    if (current == head) {
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
    } else {
        previous->next = current->next;
        if (current == tail) {
            tail = previous;
        }
    }

    delete current;
    cout << "\n Pedido removido com sucesso!" << endl;
    TerminalUtils::pause();
}


*/
