#ifndef _MANAGE_PATIENTS_MENU_
#define _MANAGE_PATIENTS_MENU_

#include "model/Heap.hpp"

void managePatientsMenu(Heap& priorityQueue, LinkedStack& actions, DoublyLinkedList& dropoutsList, int currentTime);

#endif


/*
2 - Gerenciar pacientes
    1 - Reclassificar paciente
    2 - Registrar desistência
    3 - Desfazer última ação
    0 - Voltar
*/