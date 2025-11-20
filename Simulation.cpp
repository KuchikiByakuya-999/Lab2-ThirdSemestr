#include "Simulation.h"
#include <iostream>
#include <algorithm>
#include <map>

using namespace std;

Simulation::Simulation(int w, int h, int t) 
    : width(w), height(h), turns(t) {}

Simulation::~Simulation() {
    for (auto animal : animals) {
        delete animal;
    }
}

void Simulation::addAnimal(Animal* animal) {
    animals.push_back(animal);
}

void Simulation::run() {
    for (int turn = 0; turn < turns; turn++) {
        cout << "=== Turn " << turn + 1 << " ===" << endl;
        
        // Отладочный вывод перед каждым этапом
        cout << "Before move - Animals: " << animals.size() << endl;
        for (size_t i = 0; i < animals.size(); i++) {
            cout << "  " << i << ": " << animals[i]->getType() 
                      << " at (" << animals[i]->getX() << "," << animals[i]->getY() << ")"
                      << " age=" << animals[i]->getAge();
            if (animals[i]->getType() == "Predator") {
                auto predator = static_cast<Predator*>(animals[i]);
                cout << " meals=" << predator->getMeals();
            }
            cout << endl;
        }
        
        movePhase();
        feedingPhase();
        agingPhase();
        reproductionPhase();
        extinctionPhase();
        
        cout << "After turn " << turn + 1 << " - Animals: " << animals.size() << endl;
        cout << endl;
    }
}

void Simulation::printResult() const {
    vector<vector<string>> grid(height, vector<string>(width, "*"));
    
    for (auto animal : animals) {
        int x = animal->getX();
        int y = animal->getY();
        
        if (grid[y][x] == "*") {
            grid[y][x] = (animal->getType() == "Predator") ? "-1" : "+1";
        } else {
            if (animal->getType() == "Predator") {
                if (grid[y][x][0] == '+') {
                    grid[y][x] = "-1";
                } else if (grid[y][x][0] == '-') {
                    int count = stoi(grid[y][x].substr(1)) + 1;
                    grid[y][x] = "-" + to_string(count);
                }
            } else {
                if (grid[y][x][0] == '-') {
                    grid[y][x] = "+1";
                } else if (grid[y][x][0] == '+') {
                    int count = stoi(grid[y][x].substr(1)) + 1;
                    grid[y][x] = "+" + to_string(count);
                }
            }
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            cout << grid[i][j];
            if (j < width - 1) cout << " ";
        }
        cout << endl;
    }
}

void Simulation::movePhase() {
    for (auto animal : animals) {
        animal->move(width, height);
    }
}

void Simulation::feedingPhase() {
    // Создаем карту клеток для быстрого поиска
    map<pair<int, int>, vector<size_t>> cellMap;
    
    for (size_t i = 0; i < animals.size(); i++) {
        auto key = make_pair(animals[i]->getX(), animals[i]->getY());
        cellMap[key].push_back(i);
    }
    
    vector<bool> eaten(animals.size(), false);
    
    // Обрабатываем каждую клетку
    for (auto& [cell, indices] : cellMap) {
        // Находим хищников в этой клетке
        vector<size_t> predatorIndices;
        vector<size_t> preyIndices;
        
        for (size_t idx : indices) {
            if (eaten[idx]) continue;
            
            if (animals[idx]->getType() == "Predator") {
                predatorIndices.push_back(idx);
            } else {
                preyIndices.push_back(idx);
            }
        }
        
        // Если есть хищники и жертвы в одной клетке
        if (!predatorIndices.empty() && !preyIndices.empty()) {
            // Первый хищник съедает всех жертв
            auto firstPredator = static_cast<Predator*>(animals[predatorIndices[0]]);
            
            for (size_t preyIdx : preyIndices) {
                firstPredator->eat();
                eaten[preyIdx] = true;
            }
        }
    }
    
    // Удаляем съеденных жертв
    vector<Animal*> survivingAnimals;
    for (size_t i = 0; i < animals.size(); i++) {
        if (!eaten[i]) {
            survivingAnimals.push_back(animals[i]);
        } else {
            delete animals[i];
        }
    }
    animals = survivingAnimals;
}

void Simulation::agingPhase() {
    for (auto animal : animals) {
        animal->increaseAge();
    }
}

void Simulation::reproductionPhase() {
    vector<Animal*> newAnimals;
    
    for (auto animal : animals) {
        if (animal->shouldReproduce()) {
            Animal* child = animal->createChild();
            newAnimals.push_back(child);
            
            if (animal->getType() == "Predator") {
                auto predator = static_cast<Predator*>(animal);
                predator->resetMeals();
            }
        }
    }
    
    animals.insert(animals.end(), newAnimals.begin(), newAnimals.end());
}

void Simulation::extinctionPhase() {
    vector<Animal*> survivingAnimals;
    
    for (auto animal : animals) {
        if (!animal->shouldDie()) {
            survivingAnimals.push_back(animal);
        } else {
            delete animal;
        }
    }
    
    animals = survivingAnimals;
}