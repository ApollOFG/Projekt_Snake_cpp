#include "plansza.h"
#include <iostream>
#include <stdexcept>

Plansza::Plansza(int sz, int wys) {
    if (sz < 5 || wys < 5) {
        throw std::invalid_argument("Wymiary planszy musza wynosic minimum 5x5!");
    }
    szerokosc = sz;
    wysokosc = wys;
}

bool Plansza::czyPozaArena(Punkt p) const {
    return (p.x < 0 || p.x >= szerokosc || p.y < 0 || p.y >= wysokosc);
}

int Plansza::getSzerokosc() const {
    return szerokosc;
}

int Plansza::getWysokosc() const {
    return wysokosc;
}

void Plansza::rysujScene(const Waz& waz, const jablko& Jablko) const {
    
    for (int i = 0; i < szerokosc + 2; i++) {
        std::cout << "#";
    }
    std::cout << "\n";

    for (int y = 0; y < wysokosc; y++) {
        std::cout << "#"; 
        for (int x = 0; x < szerokosc; x++) {
            Punkt aktualnePole = {x, y};

            if (aktualnePole == Jablko.getPozycja()) {
                std::cout << "*";
            } else {
                bool narysowanoSegment = false;
                for (const Punkt& seg : waz.getSegmenty()) {
                    if (aktualnePole == seg) {
                        std::cout << "O";
                        narysowanoSegment = true;
                        break;
                    }
                }
                if (!narysowanoSegment) {
                    std::cout << " ";
                }
            }
        }
        std::cout << "#\n";
    }

    for (int i = 0; i < szerokosc + 2; i++) {
        std::cout << "#";
    }
    std::cout << "\n";
}