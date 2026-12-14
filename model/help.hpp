#ifndef HELP
#define HELP

#include <vector>
#include "Patient.hpp"

using namespace std;

class help {
    private:
        vector<int> position;
        vector<Patient> data;

    public:
        help();
        ~help();

        void insert(const Patient p);
        Patient removeTop();
        void removeTop(int i);
        const Patient peek() const; // recebe &
        const Patient get(int i) const; // recebe &
    };

    help::help() {
    }

    help::~help() {
    }


#endif