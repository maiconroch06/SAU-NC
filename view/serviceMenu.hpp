#ifndef _SERVICE_MENU_
#define _SERVICE_MENU_

#include "model/Heap.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"

void serviceMenu(Heap& priorityQueue, LinkedStack& actions, LinkedQueue& historicPatients, int currentTime);

#endif


/*
1 - Atendimento
    1 - Registrar chegada
    2 - Chamar próximo paciente
    3 - Consultar próximo
    4 - Listar fila de espera
    0 - Voltar
*/