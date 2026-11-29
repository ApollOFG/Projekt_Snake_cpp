#include "Waz.h"
#include <iostream>
using namespace std;

Waz::Waz(int startX, int startY) : ObiektNaPlanszy(startX, startY){

    segmenty.push_back({startX, startY});
    kierunek = {1, 0};
}

void Waz::rysuj() {
        cout << "O";
}

void Waz::zmienKierunek(Punkt nowyPunkt){
        if (kierunek.x + nowyPunkt.x != 0 || kierunek.y + nowyPunkt.y != 0) {
        kierunek = nowyPunkt;
        }
}

void Waz::jedz(){
    for(size_t i = segmenty.size() - 1; i > 0; i--){
        segmenty[i] = segmenty[i-1];
    }
    segmenty[0] = segmenty[0] + kierunek;

    pozycja = segmenty[0];
}

void Waz::dodajSegment(){
    segmenty.push_back(segmenty.back());
}
Punkt Waz::getGlowa() const {
    return segmenty[0];
}
bool Waz::czyZderzenieZeSoba() const {
    for (size_t i = 1; i < segmenty.size(); i++) {
    if (segmenty[0] == segmenty[i]){
            return true;
    }
    }
    return false;
}
const std::vector<Punkt>& Waz::getSegmenty() const {
    return segmenty;
}