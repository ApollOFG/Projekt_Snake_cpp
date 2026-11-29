#pragma once
#include "jablko.h"
#include "ObiektNaPlanszy.h"
#include "plansza.h"
#include "Punkty.h"
#include "Waz.h"
#include <vector>


class SilnikGry{
    private:
    Plansza plansza;
    Waz gracz;
    jablko bonus;
    Punkty wynik;
    bool czyKoniec;

    std::vector<ObiektNaPlanszy*> obiekt_plansza;

    bool czyWcisnietoKlawisz();
    void obsluzWejscie();
    void aktualizujLogike();
    void rysujKlatke();

    public:
    SilnikGry(int szerokoscPlanszy, int wysokoscPlanszy);

    void uruchom();
};

