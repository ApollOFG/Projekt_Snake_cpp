#include "jablko.h"
#include <iostream>
#include <cstdlib>
using namespace std;
jablko::jablko(int startX, int startY) : ObiektNaPlanszy(startX,startY) {

}
void jablko::rysuj() {
    cout << "*";
}
void jablko:: zmienPozycje(int maxX, int maxY){
    pozycja.x = rand() % maxX;
    pozycja.y = rand() % maxY;
}

Punkt jablko :: getPozycja() const{
    return pozycja;
}