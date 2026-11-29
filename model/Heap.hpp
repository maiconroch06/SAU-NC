// Funcao: Definir a ordem de atendimento de acordo com a prioridade do paciente.
// Min-Heap de pacientes implementado sobre vetor

#ifndef _HEAP_
#define _HEAP_

#include <vector>

#include "model/Patient.hpp"

using namespace std;

class Heap {
    private:
        vector<Patient> data;   // armazenamento do heap

        // Indices de pai e filhos
        int parent(int i) const;
        int leftChild(int i) const;
        int rightChild(int i) const;

        // Criterio de comparacao: true se "a" deve ser chamado antes de "b"
        bool hasPrecedence(const Patient& a, const Patient& b) const;

        int indexOf(int id) const;                       // procura o indice do paciente pelo id (-1 se nao achar)
        void swapNodes(int i, int j);                    // troca dois nos
        void siftUp(int i);                              // sobe enquanto tiver precedencia sobre o pai
        void siftDown(int i);                            // desce enquanto algum filho tiver precedencia sobre ele
        Patient removeAt(int i);                         // remove o no do indice i

    public:
        void insert(const Patient& patient);
        Patient removeTop();
        const Patient& peek() const;
        bool contains(int id) const;
        const Patient& get(int id) const;
        Patient removeById(int id);
        void changePriority(int id, int newPriority);
        int size() const;
        bool isEmpty() const;
};

#endif

// Regra de indice i:
//      pai = (i-1)/2,
//          filho esquerdo = 2i+1,
//          filho direito = 2i+2