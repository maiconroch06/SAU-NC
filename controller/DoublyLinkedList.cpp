#include "../model/DoublyLinkedList.hpp"

using namespace std;

// construtor
DoublyLinkedList::DoublyLinkedList() {
    head = nullptr;
    tail = nullptr;
    quantity = 0;
}

// destrutor
DoublyLinkedList::~DoublyLinkedList() {
    while (!isEmpty()) {
        removeTop();
    }
}

// insere um novo pedido inserido no início
void DoublyLinkedList::insert(Patient& patient) {
    NodeList* newNode = new NodeList();
    
    // Prepara o Nó
    newNode->data = patient;
    newNode->next = head;
    newNode->previous = nullptr;
    
    if (isEmpty()) {        // Caso a lista esteja vazia, tail aponta para o Novo Nó
        tail = newNode;
    } else {                // Caso a lista não esteja vazia, o proximo
        head->previous = newNode;
    }
    
    head = newNode;
    quantity++;
}

Patient DoublyLinkedList::removeById(int id) {
    if (this->isEmpty()) {
        throw runtime_error("LinkedList vazio");
    }
    
    NodeList* current = head;
    
    // Procura o objeto pelo número
    while (current != nullptr && current->data.getId() != id) {
            current = current->next;
        }
        
    // Objeto não encontrado
    if (current == nullptr) {
        throw runtime_error("Objeto nao encontrado");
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

    // Pega o objeto do nó
    Patient patient = current->data;
    
    quantity--;
    delete current;
    return patient;
}

Patient DoublyLinkedList::removeTop() {
    if (isEmpty()) {
        throw runtime_error("LinkedList vazio");
    }

    // Acesso o nó do topo
    NodeList* current = head;
    
    // Altero o topo para o proximo
    head = head->next;
    
    // Acesso o objeto do nó
    if (head != nullptr) {
        head->previous = nullptr;
    } else {
        tail = nullptr;
    }

    Patient removed = current->data;
    quantity--;
    delete current;
    return removed;
}

// 
NodeList* DoublyLinkedList::getHead() const {
    return head;
}

// Retorna o tamanho da lista
int DoublyLinkedList::size() const {
    return quantity;
}

// Verifica se a lista está vazia
bool DoublyLinkedList::isEmpty() const {
    return head == nullptr;
}
