#pragma once
#include "Waz.h"
#include "jablko.h"
#include "ObiektNaPlanszy.h"

class Plansza{
    private:
        int szerokosc;
        int wysokosc;
    public:
        Plansza(int sz, int wys);

        bool czyPozaArena(Punkt p) const;
        int getSzerokosc() const;
        int getWysokosc() const;

        void rysujScene(const Waz& waz, const jablko& Jablko ) const;
};