#ifndef PREY_H
#define PREY_H

#include "Animal.h"
#include <string>

class Prey : public Animal {
private:
    int reproductionCount;

public:
    Prey(int x, int y, int d, int k);
    
    std::string getType() const override;
    bool shouldReproduce() const override;
    Animal* createChild() const override;
};

#endif