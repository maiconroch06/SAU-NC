#include "../models/LinkedStack.hpp"
#include "../models/LinkedQueue.hpp"
#include "../models/DoublyLinkedList.hpp"
#include "../utils/TerminalUtils.hpp"

using namespace std;

// Construtor
LinkedQueue::LinkedQueue() {
    head = nullptr;
    tail = nullptr;
    quantatyOrders = 0;
    counterOrders = LinkedStack();
}

// Destrutor
LinkedQueue::~LinkedQueue() {
    while (head != nullptr) {
        NodeQueue* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}

// insere um novo elemento no final da fila
void LinkedQueue::enqueue(Order& order) {
    NodeQueue* newNode = new NodeQueue();

    // int number = getQuantatyOrders() + 1;
    // order.setNumber(number);

    setQuantatyOrders(getQuantatyOrders() + 1);

    newNode->data = order;
    newNode->next = nullptr;

    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

// remove o primeiro elemento da fila
void LinkedQueue::dequeue() {
    if (this->isEmpty()) {
        //cerr << "\n # Erro: Fila vazia!" << endl;
        return;
    }

    NodeQueue* auxPtr = head;
    head = head->next;

    if (head == nullptr) {
        tail = nullptr;
    }

    delete auxPtr;
    quantatyOrders--;
}

NodeQueue* LinkedQueue::search(int number) {
    if (this->isEmpty()) {
        //cerr << " # Erro: Pedido não encontrado!" << endl;
        return nullptr;
    }

    NodeQueue* node = head;
    while (node != nullptr && node->data.getNumber() != number) {
        node = node->next;
    }

    if (node == nullptr) {
        //cerr << " # Erro: Pedido nao encontrado!" << endl;
        return nullptr;
    }

    //node->data.showOrder();
    return node;
}

// verifica se a fila está vazia
bool LinkedQueue::isEmpty() const {
    return (head == nullptr);
}

// retorna o valor do primeiro elemento da fila sem removê-lo
int LinkedQueue::peek() const {
    if (isEmpty()) {
        //cerr << "\n # Erro: Fila vazia!" << endl;
        return -1;
    }
    head->data.showOrder();
    return 0;
}

// Desfazer uma alteração do pedido
void LinkedQueue::undoOrder(int numberOrder) {
    if (this->isEmpty()) {
        //cerr << " # Lista Vazia! #" << endl;
        return;
    }

    // Busca o nó na fila
    NodeQueue* node = this->search(numberOrder);

    // Validação de ponteiro nulo
    if (node == nullptr) {
        //cerr << "\n # Erro: Pedido nao encontrado! #" << endl;
        return;
    }

    // Verifica se 
    if (node->orderChanges.isEmpty()) {
        //cerr << " Operacao cancelada! Nenhuma alteracao do pedido encontrada.";
        return;
    }

    node->data = node->orderChanges.pop();
    cout << "\n> Ultima alteracao desfeita com sucesso!" << endl;
    TerminalUtils::pause();
}


// exibe todos os pedidos da lista, porém, mostra apenas o número do pedido e o nome do cliente
void LinkedQueue::showOrders() const {
    NodeQueue* current = head;

    while (current != nullptr) {
        cout << "    Numero: " << current->data.getNumber() << endl;
        cout << "      Clinte: " << current->data.getClient() << endl;
        if (current->next != nullptr) cout << "------------------------------------------------" << endl;
        current = current->next;
    }
}

int LinkedQueue::getQuantatyOrders() const {
    return quantatyOrders;
}

void LinkedQueue::setQuantatyOrders(int quantatyOrders) {
    this->quantatyOrders = quantatyOrders;
}

void LinkedQueue::removeOrder(int index) {
    if (isEmpty()) {
        //cerr << "\n # Erro: Fila vazia!" << endl;
        return;
    }

    NodeQueue* current = head;
    NodeQueue* previous = nullptr;

    while (current != nullptr && current->data.getNumber() != index) {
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
    quantatyOrders--;
    cout << "\n Pedido removido com sucesso!" << endl;
    TerminalUtils::pause();
}
