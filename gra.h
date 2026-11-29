#pragma once
#include "jablko.h"
#include "ObiektNaPlanszy.h"
#include "plansza.h"
#include "Punkty.h"
#include "Waz.h"
#include <vector>


enum PoziomTrudnosci{
    WOLNY = 200000,
    NORMALNY = 120000,
    SZYBKI = 80000
};


class SilnikGry{
    private:
    Plansza plansza;
    Waz gracz;
    jablko bonus;
    Punkty wynik;
    bool czyKoniec;
    int predkoscGry;

    std::vector<ObiektNaPlanszy*> obiekt_plansza;

    bool czyWcisnietoKlawisz();
    void obsluzWejscie();
    void aktualizujLogike();
    void rysujKlatke();

    public:
    SilnikGry(int szerokoscPlanszy, int wysokoscPlanszy, PoziomTrudnosci poziom);

    void uruchom();
};

