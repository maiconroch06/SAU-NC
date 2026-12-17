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
    this->priorityChange = 0;
    this->waitTimePriority = 0;
    this->waitTimeTotal = 0;
}

Patient::Patient(const string& name, const int age, const string& complaint, const int priority, const int currentTime) {
    Patient::globalCounter++;
    this->id = Patient::globalCounter;
    
    this->name = name;
    this->age = age;
    this->complaint = complaint;
    this->priority = priority;
    this->arrival = currentTime;
    this->priorityChange = currentTime;
    this->waitTimePriority = 0;
    this->waitTimeTotal = 0;
}

/* =-=-=-=-=-=-=-=-=-=-=-= OUTROS METODOS =-=-=-=-=-=-=-=-=-=-=-= */

// Dados Completos
void Patient::show() const {
    cout << "  - Senha: "           << getId()       << "         - Paciente: "    << getName()                  << endl;
    cout << "  - Idade: "           << getAge()      << "         - Queixa: "      << getComplaint()             << endl;
    cout << "  - Prioridade: "      << getPriority() << "     - Tempo de Espera: " << getWaitTimePriority() << endl;
    cout << "  - Tempo de Espera Total: " << getWaitTimeTotal() << endl;
}

// Dados Resumidos -> Exibe na hora de confirmação de desistencia 
void Patient::showSummary() const {
    cout << "  - Senha: " << getId() << "  - Paciente: " << getName() << "  - Prioridade: " << getPriority() << endl;
}

//
void Patient::reclassify(int newPriority, int currentTime) {
    this->priority = newPriority;       // Atualiza a prioridade
    this->waitTimePriority = 0;         // Reseta o tempo de espera da prioridade
    this->priorityChange = currentTime; // Atualiza o tempo que foi feita a reclacificação. 
    setWaitTimeTotal(currentTime);      // Define ou atualiza o tempo total de espera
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

int Patient::getPriorityChange() const {
    return this->priorityChange;
}

int Patient::getWaitTimePriority() const {
    return this->waitTimePriority;
}

int Patient::getWaitTimeTotal() const {
    return this->waitTimeTotal;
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

void Patient::setPriorityChange(int priorityChange) {
    this->priorityChange = priorityChange;
}

void Patient::setWaitTimePriority(int currentTime) {
    this->waitTimePriority = currentTime - priorityChange;
}

void Patient::setWaitTimeTotal(int currentTime) {
    this->waitTimeTotal = currentTime - arrival;
}
