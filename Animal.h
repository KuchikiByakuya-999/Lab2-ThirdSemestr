#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>

class Animal {
protected:
    int x, y;
    int direction;
    int age;
    int k;
    int maxAge;
    int moveCount;

public:
    Animal(int x, int y, int d, int k);
    virtual ~Animal() = default;

    virtual std::string getType() const = 0;
    virtual bool shouldReproduce() const = 0;
    virtual Animal* createChild() const = 0;

    void move(int width, int height);
    void increaseAge();
    bool shouldDie() const;
    
    int getX() const { return x; }
    int getY() const { return y; }
    int getAge() const { return age; }
    int getDirection() const { return direction; }

protected:
    void changeDirection();
};

#endif