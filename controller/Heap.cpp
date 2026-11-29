#include "model/Heap.hpp"

#include <stdexcept>

// ======================= PRIVADOS =======================

int Heap::parent(int i) const {
    return (i - 1) / 2;
}

int Heap::leftChild(int i) const {
    return 2 * i + 1;
}

int Heap::rightChild(int i) const {
    return 2 * i + 2;
}

// 1) menor prioridade (numero menor = mais grave) vem primeiro
// 2) mesma prioridade: quem chegou antes vem primeiro
// 3) mesma prioridade e chegada: menor id vem primeiro
bool Heap::hasPrecedence(const Patient& a, const Patient& b) const {
    if (a.getPriority() != b.getPriority()) {
        return a.getPriority() < b.getPriority();
    }

    if (a.getArrival() != b.getArrival()) {
        return a.getArrival() < b.getArrival();
    }

    return a.getId() < b.getId();
}

// Busca linear: percorre o vetor ate achar o id
int Heap::indexOf(int id) const {
    for (int i = 0; i < size(); i++) {
        if (data[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

// Troca dois nos do vetor
void Heap::swapNodes(int i, int j) {
    Patient temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

// Sobe o no enquanto ele tiver precedencia sobre o pai
void Heap::siftUp(int i) {
    while (i > 0 && hasPrecedence(data[i], data[parent(i)])) {
        swapNodes(i, parent(i));
        i = parent(i);
    }
}

// Desce o no enquanto algum filho tiver precedencia sobre ele
void Heap::siftDown(int i) {
    int n = size();

    while (true) {
        int best = i;                 // quem tem mais precedencia entre o no e os filhos
        int left = leftChild(i);
        int right = rightChild(i);

        if (left < n && hasPrecedence(data[left], data[best])) {
            best = left;
        }
        if (right < n && hasPrecedence(data[right], data[best])) {
            best = right;
        }
        if (best == i) {
            break;                    // o no ja esta no lugar certo
        }

        swapNodes(i, best);
        i = best;
    }
}

// Leva o no para o fim, apaga e reorganiza o que veio ocupar o lugar dele
Patient Heap::removeAt(int i) {
    int last = size() - 1;

    swapNodes(i, last);
    Patient removed = data[last];
    data.pop_back();

    if (i < last) {                   // o elemento que veio do fim pode precisar
        siftUp(i);                    // subir...
        siftDown(i);                  // ...ou descer (so um dos dois se move)
    }
    return removed;
}

// ======================= PUBLICOS =======================

// Coloca no fim do vetor e sobe ate a posicao correta
// (o id e gerado pelo sistema e nunca se repete, entao nao ha checagem de duplicado)
void Heap::insert(const Patient& patient) {
    data.push_back(patient);
    siftUp(size() - 1);
}

// Remove e devolve a raiz (maior precedencia)
Patient Heap::removeTop() {
    if (isEmpty()) {
        throw std::runtime_error("Heap vazio");
    }
    return removeAt(0);
}

// Mostra a raiz sem remover
const Patient& Heap::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap vazio");
    }
    return data[0];
}

// Verifica se o id esta no heap
bool Heap::contains(int id) const {
    return indexOf(id) != -1;
}

// Devolve o paciente de um id sem remover
const Patient& Heap::get(int id) const {
    int i = indexOf(id);
    if (i == -1) {
        throw std::runtime_error("Paciente nao esta no heap");
    }
    return data[i];
}

// Remove um paciente qualquer pelo id
Patient Heap::removeById(int id) {
    int i = indexOf(id);
    if (i == -1) {
        throw std::runtime_error("Paciente nao esta no heap");
    }
    return removeAt(i);
}

// Troca a prioridade e reorganiza: mais grave sobe, menos grave desce
void Heap::changePriority(int id, int newPriority) {
    int i = indexOf(id);
    if (i == -1) {
        throw std::runtime_error("Paciente nao esta no heap");
    }

    int oldPriority = data[i].getPriority();
    data[i].setPriority(newPriority);

    if (newPriority < oldPriority) {
        siftUp(i);

    } else if (newPriority > oldPriority) {
        siftDown(i);
    }
}

int Heap::size() const {
    return data.size();
}

bool Heap::isEmpty() const {
    return data.empty();
}