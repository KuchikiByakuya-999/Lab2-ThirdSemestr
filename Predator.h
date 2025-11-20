#ifndef PREDATOR_H
#define PREDATOR_H

#include "Animal.h"
#include <string>

class Predator : public Animal {
private:
    int meals;

public:
    Predator(int x, int y, int d, int k);
    
    std::string getType() const override;
    void eat();
    void resetMeals() { meals = 0; } 
    bool shouldReproduce() const override;
    Animal* createChild() const override;
    
    int getMeals() const { return meals; }
};

#endif