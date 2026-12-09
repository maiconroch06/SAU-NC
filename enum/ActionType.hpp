#ifndef _ACTION_TYPE_HPP
#define _ACTION_TYPE_HPP

enum class ActionType {
    ARRIVAL,      // Registrar chegada
    RECLASSIFY,   // Reclassificar paciente
    DROPOUT       // Registrar desistência
};

#endif