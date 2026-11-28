#pragma once
#include "ObiektNaPlanszy.h"
#include <vector>

class Waz : public ObiektNaPlanszy{
    private:
        std::vector<Punkt> segmenty;
        Punkt kierunek;
    public:
        Waz(int startX, int startY);

        void rysuj() override;
        void zmienKierunek(Punkt nowyPunkt);
        void jedz();
        void dodajSegment();

        Punkt getGlowa() const;
        bool czyZderzenieZeSoba() const;
        const std::vector<Punkt>& getSegmenty() const;
};