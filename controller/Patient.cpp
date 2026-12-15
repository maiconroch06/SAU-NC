#include "../model/Patient.hpp"

using namespace std;

/* =-=-=-=-=-=-=-=-=-=-=-=-= CONSTRUTORES =-=-=-=-=-=-=-=-=-=-=-= */

Patient::Patient() {
    this->id = 0;
    this->name = "";
    this->age = 0;
    this->complaint = "";
    this->priority = 0;
    this->arrival = 0;
}

Patient::Patient(const string& name, const int age, const string& complaint, const int priority, const int currentTime) {
    Patient::globalCounter++;
    this->id = Patient::globalCounter;
    
    this->name = name;
    this->age = age;
    this->complaint = complaint;
    this->priority = priority;
    this->arrival = currentTime;
    this->waitTime = 0;
}

/* =-=-=-=-=-=-=-=-=-=-=-= OUTROS METODOS =-=-=-=-=-=-=-=-=-=-=-= */

void Patient::show() const {
    cout << "  - Senha: "           << getId()       << "         - Paciente: "    << getName()                  << endl;
    cout << "  - Idade: "           << getAge()      << "         - Queixa: "      << getComplaint()             << endl;
    cout << "  - Prioridade: "      << getPriority() << "     - Tempo de Espera: " << getWaitTime() << endl;
}

void Patient::showSummary() const {
    cout << "  - Senha: " << getId() << "  - Paciente: " << getName() << "  - Prioridade: " << getPriority() << endl;
}

/* =-=-=-=-=-=-=-=-=-=-=-= METODOS GETTERS =-=-=-=-=-=-=-=-=-=-=-= */

int Patient::getId() const {
    return this->id;
}

string Patient::getName() const {
    return this->name;
}

int Patient::getAge() const {
    return this->age;
}

string Patient::getComplaint() const {
    return this->complaint;
}

int Patient::getPriority() const {
    return this->priority;
}

int Patient::getArrival() const {
    return this->arrival;
}

int Patient::getWaitTime() const {
    return this->waitTime;
}

/* =-=-=-=-=-=-=-=-=-=-=-= METODOS SETTERS =-=-=-=-=-=-=-=-=-=-=-= */

// ID não pode ser alterado.

void Patient::setName(const string& name) {
    this->name = name;
 }

void Patient::setAge(int age) {
    this->age = age;
}

void Patient::setComplaint(const string& complaint) {
    this->complaint = complaint;
}

void Patient::setPriority(int priority) {
    this->priority = priority;
}

void Patient::setArrival(int arrival) {
    this->arrival = arrival;
}

void Patient::setWaitTime(int waitTime) {
    this->waitTime = waitTime;
}
