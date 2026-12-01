#ifndef _HEAP_
#define _HEAP_

#include <vector>
#include "Patient.hpp"

using namespace std;

// Min-Heap de pacientes implementado sobre vetor
// Funcao: Definir a ordem de atendimento de acordo com a prioridade do paciente.
class Heap {
    private:
        vector<Patient> data;   // armazenamento do heap
        vector<int> position;   // position[id] = indice do paciente em "data" (-1 se nao esta no heap)

        // Indices de pai e filhos
        int parent(int i) const;
        int leftChild(int i) const;
        int rightChild(int i) const;

        // Criterio de comparacao: true se "a" deve ser chamado antes de "b"
        bool hasPrecedence(const Patient& a, const Patient& b) const;

        void swapNodes(int i, int j);                    // troca dois nos e atualiza position
        void siftUp(int i);                              // sobe enquanto tiver precedencia sobre o pai
        void siftDown(int i);                            // desce enquanto algum filho tiver precedencia sobre ele
        Patient removeAt(int i);                         // remove o no do indice i

    public:
        Heap();
        ~Heap();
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