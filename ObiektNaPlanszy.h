#pragma once
#include "Punkt.h"


class ObiektNaPlanszy{
    protected:
        Punkt pozycja;
    public:
        ObiektNaPlanszy(int startX, int startY);

        virtual void rysuj() = 0;
};