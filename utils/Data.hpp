#ifndef _DATA_HPP_
#define _DATA_HPP_

#include "../enum/ActionType.hpp"
#include "../model/Heap.hpp"
#include "../model/LinkedStack.hpp"
#include "../model/Patient.hpp"

inline void loadData(Heap& priorityList, LinkedStack& actions, int currentTime) {
    Patient mockPatients[] = {
        Patient("Maicon", 19, "Febril", 4, currentTime),
        Patient("Samuel", 23, "Gripe", 4, currentTime),
        Patient("Ana", 27, "Quebrou a perna", 1, currentTime),
        Patient("Maria", 72, "Dor intensa nas costas, costas travada", 2, currentTime),
        Patient("Jose", 33, "Fratura exposta", 1, currentTime),
        Patient("Miguel", 12, "Limpeza nos dentes", 5, currentTime),
        Patient("Cleber", 14, "Febre alta", 3, currentTime),
        Patient("Carlos", 36, "Prego no dedo", 2, currentTime),
        Patient("Fernanda", 29, "Enxaqueca forte com vomito", 3, currentTime),
        Patient("Joao", 65, "Dor forte no peito", 1, currentTime),
        Patient("Beatriz", 21, "Crise de asma", 2, currentTime),
        Patient("Lucas", 41, "Torcao no tornozelo", 4, currentTime),
        Patient("Lucia", 58, "Renovacao de receita", 5, currentTime),
        Patient("Rafael", 30, "Corte profundo na mao", 2, currentTime),
        Patient("Mariana", 25, "Dor de garganta leve", 5, currentTime)
    };

    for (const Patient& p : mockPatients) {
        priorityList.insert(p);
        actions.push({ActionType::ARRIVAL, p});
    }
}

#endif