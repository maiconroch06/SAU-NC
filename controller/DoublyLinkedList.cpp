#include "../models/DoublyLinkedList.hpp"
#include "../utils/TerminalUtils.hpp"

using namespace std;

// construtor
DoublyLinkedList::DoublyLinkedList() {
    head = nullptr;
    tail = nullptr;
}

// destrutor
DoublyLinkedList::~DoublyLinkedList() {
    while (head != nullptr) {
        NodeList* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}

// insere um novo pedido inserido no início
void DoublyLinkedList::insert(Order& order) {
    NodeList* newNode = new NodeList();
    
    // Prepara o Nó
    newNode->data = order;
    newNode->next = head;
    newNode->previous = nullptr;
    
    if (isEmpty()) {        // Caso a lista esteja vazia, tail aponta para o Novo Nó
        tail = newNode;
    } else {                // Caso a lista não esteja vazia, o proximo
        head->previous = newNode;
    }
    
    head = newNode;
}

// insere um pedido no final da lista
void DoublyLinkedList::insertEnd(Order& order) {
    NodeList* newNode = new NodeList();
    newNode->data = order;
    newNode->next = nullptr;

    if (isEmpty()) {
        newNode->previous = nullptr;
        head = newNode;
        tail = newNode;
    } else {
        newNode->previous = tail;
        tail->next = newNode;
        tail = newNode;
    }
}

// insere um pedido em uma posição específica da lista
void DoublyLinkedList::insertIndex(Order& order, int index) {
    // Caso a posição seja no inicio
    if (index == 0) {
        insert(order);
        return;
    }

    if (isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return;
    }

    NodeList* current = head;
    
    // Vai percorrer até encontrar a possição de mudança
    for (int currentCount = 0; current != nullptr && currentCount < index; currentCount++) {
        current = current->next;
    }

    // Se o current for nulo, significa que o indice não foi encontrado
    if (current == nullptr) {
        insertEnd(order); // Inserir no fim caso o índice passe do tamanho
        return;
    }

    // Inserir no meio
    NodeList* newNode = new NodeList();
    newNode->data = order;
    newNode->next = current;
    newNode->previous = current->previous;

    if (current->previous != nullptr) {
        current->previous->next = newNode;
    } else {
        head = newNode;
    }

    current->previous = newNode;
}

// remove um pedido pelo número do pedido
int DoublyLinkedList::removeOrder(int number) {
    if (this->isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return -1;
    }

    NodeList* current = head;

    // Procura o pedido pelo número
    while (current != nullptr &&
           current->data.getNumber() != number) {
        current = current->next;
    }

    // Pedido não encontrado
    if (current == nullptr) {
        cerr << "\n # Erro: Pedido nao encontrado!" << endl;
        return -2;
    }

    // Atualiza o nó anterior ou o início da lista
    if (current->previous != nullptr) {
        current->previous->next = current->next;
    } else {
        head = current->next;
    }

    // Atualiza o próximo nó ou o final da lista
    if (current->next != nullptr) {
        current->next->previous = current->previous;
    } else {
        tail = current->previous;
    }

    // Se a lista ficou vazia, ambos devem ser nullptr
    if (head == nullptr) {
        tail = nullptr;
    }

    delete current;

    cout << "\nPedido removido com sucesso!" << endl;
    return 0;
}


// busca um pedido pelo número do pedido
NodeList* DoublyLinkedList::search(int number) const {
    if (isEmpty()) {
        cerr << "\n|          # Lista vazia!                       |" << endl;
        return nullptr;
    }

    NodeList* current = head;
    while (current != nullptr) {
        if (current->data.getNumber() == number) {
            current->data.showOrder();
            return current;
        }
        current = current->next;
    }
    // cerr << "\n|         # Erro: Pedido nao encontrado!       |" << endl;
    return nullptr;
}

// verifica se a lista está vazia
bool DoublyLinkedList::isEmpty() const {
    return head == nullptr;
}

// exibe o proximo pedido
int DoublyLinkedList::nextOrder(int index) const {
    if (isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return -1;
    }

    NodeList* current = head;
    while (current != nullptr && current->data.getNumber() != index) {
        current = current->next;
    }
    
    if (current == nullptr) {
        cerr << "\n # Erro: Pedido nao encontrado!" << endl;
        return -2;
    }

    if (current->next == nullptr) {
        return head->data.getNumber();
    }

    return current->next->data.getNumber();
}

// exibe o pedido anterior
int DoublyLinkedList::previousOrder(int index) const {
    if (isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return -1;
    }

    NodeList* current = head;
    while (current != nullptr && current->data.getNumber() != index) {
        current = current->next;
    }
    
    if (current == nullptr) {
        cerr << "\n # Erro: Pedido nao encontrado!" << endl;
        return -2;
    }

    if (current->previous == nullptr) {
        return tail->data.getNumber();
    }

    return current->previous->data.getNumber();
}
