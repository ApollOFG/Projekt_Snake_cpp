# pragma once
#include "ObiektNaPlanszy.h"

class jablko : public ObiektNaPlanszy{
    public:
    jablko(int startX, int startY);

    void rysuj() override;

    void zmienPozycje(int maxX, int maxY);

    Punkt getPozycja() const;
};
