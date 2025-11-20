#include "Animal.h"
#include <iostream>

Animal::Animal(int x, int y, int d, int k) 
    : x(x), y(y), direction(d), age(0), k(k), moveCount(0) {}

void Animal::move(int width, int height) {
    int moveDistance = (getType() == "Predator") ? 2 : 1;
    
    for (int i = 0; i < moveDistance; i++) {
        switch (direction) {
            case 0: y = (y - 1 + height) % height; break; // Вверх
            case 1: x = (x + 1) % width; break;          // Вправо
            case 2: y = (y + 1) % height; break;         // Вниз
            case 3: x = (x - 1 + width) % width; break;  // Влево
        }
    }
    
    moveCount++;
    if (moveCount % k == 0) {
        changeDirection();
    }
}

void Animal::increaseAge() {
    age++;
}

bool Animal::shouldDie() const {
    return age >= maxAge;
}

void Animal::changeDirection() {
    direction = (direction + 1) % 4;
}