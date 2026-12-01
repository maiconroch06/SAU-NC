#ifndef _ON_CALL_MENU_
#define _ON_CALL_MENU_

#include "model/Heap.hpp"
#include "model/DoublyLinkedList.hpp"
#include "model/LinkedQueue.hpp"
#include "model/LinkedStack.hpp"

void onCallMenu(Heap& priorityList, LinkedStack& actions, LinkedQueue& historicPatients, DoublyLinkedList& dropoutsList, int& currentTime);

#endif


/*
3 - Plantão
    1 - Avançar relógio
    2 - Relatório do plantão
    0 - Voltar
*/