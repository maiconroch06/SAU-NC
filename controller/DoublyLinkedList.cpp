#include "../model/DoublyLinkedList.hpp"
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
}

// insere um pedido no final da lista
void DoublyLinkedList::insertEnd(Patient& patient) {
    NodeList* newNode = new NodeList();
    newNode->data = patient;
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
void DoublyLinkedList::insertId(Patient& patient, int id) {
    // Caso a posição seja no inicio
    if (id == 0) {
        insert(patient);
        return;
    }

    if (isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return;
    }

    NodeList* current = head;
    
    // Vai percorrer até encontrar a possição de mudança
    for (int currentCount = 0; current != nullptr && currentCount < id; currentCount++) {
        current = current->next;
    }

    // Se o current for nulo, significa que o indice não foi encontrado
    if (current == nullptr) {
        insertEnd(patient); // Inserir no fim caso o índice passe do tamanho
        return;
    }

    // Inserir no meio
    NodeList* newNode = new NodeList();
    newNode->data = patient;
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
int DoublyLinkedList::removePatient(int id) {
    if (this->isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return -1;
    }

    NodeList* current = head;

    // Procura o pedido pelo número
    while (current != nullptr &&
           current->data.getId() != id) {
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
NodeList* DoublyLinkedList::search(int id) const {
    if (isEmpty()) {
        cerr << "\n|          # Lista vazia!                       |" << endl;
        return nullptr;
    }

    NodeList* current = head;
    while (current != nullptr) {
        if (current->data.getId() == id) {
            current->data.show();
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
int DoublyLinkedList::nextPatient(int id) const {
    if (isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return -1;
    }

    NodeList* current = head;
    while (current != nullptr && current->data.getId() != id) {
        current = current->next;
    }
    
    if (current == nullptr) {
        cerr << "\n # Erro: Pedido nao encontrado!" << endl;
        return -2;
    }

    if (current->next == nullptr) {
        return head->data.getId();
    }

    return current->next->data.getId();
}

// exibe o pedido anterior
int DoublyLinkedList::previousPatient(int id) const {
    if (isEmpty()) {
        cerr << "\n # Erro: Lista vazia!" << endl;
        return -1;
    }

    NodeList* current = head;
    while (current != nullptr && current->data.getId() != id) {
        current = current->next;
    }
    
    if (current == nullptr) {
        cerr << "\n # Erro: Pedido nao encontrado!" << endl;
        return -2;
    }

    if (current->previous == nullptr) {
        return tail->data.getId();
    }

    return current->previous->data.getId();
}
