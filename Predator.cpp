#include "Predator.h"

Predator::Predator(int x, int y, int d, int k) 
    : Animal(x, y, d, k), meals(0) {
    maxAge = 15;
}

std::string Predator::getType() const {
    return "Predator";
}

void Predator::eat() {
    meals++;
}

bool Predator::shouldReproduce() const {
    return meals == 2;
}

Animal* Predator::createChild() const {
    return new Predator(x, y, direction, k);
}