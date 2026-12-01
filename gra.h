#pragma once
#include "jablko.h"
#include "ObiektNaPlanszy.h"
#include "plansza.h"
#include "Punkty.h"
#include "Waz.h"
#include <SFML/Graphics.hpp>
#include <vector>


enum PoziomTrudnosci{
    WOLNY = 120000,
    NORMALNY = 90000,
    SZYBKI = 60000
};


class SilnikGry{
    private:
    Plansza plansza;
    Waz gracz;
    jablko bonus;
    Punkty wynik;
    bool czyKoniec;
    int predkoscGry;
    const int RozmiarPola = 35;
    sf::RenderWindow okno;
    

    std::vector<ObiektNaPlanszy*> obiekt_plansza;

    // bool czyWcisnietoKlawisz();
    void obsluzWejscie();
    void aktualizujLogike();
    void rysujKlatke();

    public:
    SilnikGry(int szerokoscPlanszy, int wysokoscPlanszy, PoziomTrudnosci poziom);

    void uruchom();
};

