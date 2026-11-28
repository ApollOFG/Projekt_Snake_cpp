#include "Punkty.h"

Punkty :: Punkty(){
    liczPunktow = 0;

}

void Punkty::dodajPunkty (int ilosc) {
    liczPunktow += ilosc;

}
int Punkty :: getPunkty() const {
    return liczPunktow;
}

std::ostream& operator<<(std::ostream& os, const Punkty& p){
    os << "Wynik: " << p.liczPunktow;
    return os;
}