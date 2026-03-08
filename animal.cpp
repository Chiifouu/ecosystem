#include "animal.hpp"

Animal::Animal(int x, int y, bool sexe)
    : x(x), y(y), age(0), faim(0), sexe(sexe), aBougeCeTour(false) {}

int Animal::getX() const { return x; }
int Animal::getY() const { return y; }
void Animal::setPosition(int nx, int ny) { x = nx; y = ny; }
bool Animal::getSexe() const { return sexe; }
bool Animal::aBouge() const { return aBougeCeTour; }
void Animal::setBouge(bool b) { aBougeCeTour = b; }
