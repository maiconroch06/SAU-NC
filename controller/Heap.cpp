#include "../model/Heap.hpp"

#include <stdexcept>

// ======================= PRIVADOS =======================

// Nó Pai
int Heap::parent(int i) const {
    return (i - 1) / 2;
}

// Nó Filho Esquerdo
int Heap::leftChild(int i) const {
    return 2 * i + 1;
}

// Nó Filho Direito
int Heap::rightChild(int i) const {
    return 2 * i + 2;
}

// Críterios de Ordenação
bool Heap::hasPrecedence(const Patient& a, const Patient& b) const {
    // Menor prioridade (numero menor = mais grave) vem primeiro
    if (a.getPriority() != b.getPriority()) {
        return a.getPriority() < b.getPriority();
    }

    // Mesma prioridade: quem chegou antes vem primeiro
    if (a.getArrival() != b.getArrival()) {
        return a.getArrival() < b.getArrival();
    }

    // Mesma prioridade e chegada: menor id vem primeiro
    return a.getId() < b.getId();
}

// Troca dois nos do vetor e atualiza o vetor position
void Heap::swapNodes(int i, int j) {
    Patient temp = data[i];
    data[i] = data[j];
    data[j] = temp;

    position[data[i].getId()] = i;
    position[data[j].getId()] = j;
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
    position[removed.getId()] = -1;   // o paciente nao esta mais no heap

    if (i < last) {                   // o elemento que veio do fim pode precisar
        siftUp(i);                    // subir...
        siftDown(i);                  // ...ou descer (so um dos dois se move)
    }
    return removed;
}

// ======================= PUBLICOS =======================

Heap::Heap() {
    this->data.clear();
    this->position.clear();
}

Heap::~Heap() {
    this->data.clear();
    this->position.clear();
}

// Coloca no fim do vetor e sobe ate a posicao correta
void Heap::insert(const Patient& patient) {
    int id = patient.getId();

    if (contains(id)) {
        throw runtime_error("Paciente ja esta no heap");
    }
    if (id >= (int)position.size()) {
        position.resize(id + 1, -1);  // garante espaco para o id
    }

    data.push_back(patient);
    position[id] = size() - 1;
    siftUp(size() - 1);
}

// Remove e devolve a raiz (maior precedencia)
Patient Heap::removeTop() {
    if (isEmpty()) {
        throw runtime_error("Heap vazio");
    }
    return removeAt(0);
}

// Mostra a raiz sem remover
const Patient& Heap::peek() const {
    if (isEmpty()) {
        throw runtime_error("Heap vazio");
    }
    return data[0];
}

// Verifica se o id esta no heap, usando o vetor position
bool Heap::contains(int id) const {
    if (id < 0 || id >= (int)position.size()) return false;   // id fora do vetor
    return position[id] != -1;                                // -1 = nao esta no heap
}

// Devolve o paciente de um id sem remover
const Patient& Heap::get(int id) const {
    if (!contains(id)) {
        throw runtime_error("Paciente nao esta no heap");
    }
    return data[position[id]];
}

// Remove um paciente qualquer pelo id
Patient Heap::removeById(int id) {
    if (!contains(id)) {
        throw runtime_error("Paciente nao esta no heap");
    }
    return removeAt(position[id]);
}

// Troca a prioridade e reorganiza: mais grave sobe, menos grave desce
void Heap::changePriority(int id, int newPriority) {
    if (!contains(id)) {
        throw runtime_error("Paciente nao esta no heap");
    }

    int i = position[id];             // posicao ja conhecida: sem busca linear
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