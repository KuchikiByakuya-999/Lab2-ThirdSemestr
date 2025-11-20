#ifndef SIMULATION_H
#define SIMULATION_H

#include "Animal.h"
#include "Predator.h"
#include "Prey.h"
#include <vector>
#include <memory>

class Simulation {
private:
    int width, height, turns;
    std::vector<Animal*> animals;

    void movePhase();
    void feedingPhase();
    void agingPhase();
    void reproductionPhase();
    void extinctionPhase();

public:
    Simulation(int w, int h, int t);
    ~Simulation();
    
    void addAnimal(Animal* animal);
    void run();
    void printResult() const;
    
    int getAnimalCount() const { return animals.size(); }
    const std::vector<Animal*>& getAnimals() const { return animals; }
};

#endif