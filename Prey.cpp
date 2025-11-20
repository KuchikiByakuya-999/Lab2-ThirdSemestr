#include "Prey.h"

using namespace std;

Prey::Prey(int x, int y, int d, int k) 
    : Animal(x, y, d, k), reproductionCount(0) {
    maxAge = 10;
}

string Prey::getType() const {
    return "Prey";
}

bool Prey::shouldReproduce() const {
    if ((age == 5 || age == 10) && reproductionCount < 2) {
        return true;
    }
    return false;
}

Animal* Prey::createChild() const {
    return new Prey(x, y, direction, k);
}