#pragma once

struct Punkt {
    int x;
    int y;

    bool operator == (const Punkt& inny) const{
        return (x == inny.x && y == inny.y);
    }

    Punkt operator+(const Punkt& inny) const{
            Punkt wynik;
            wynik.x = x + inny.x;
            wynik.y = y + inny.y;
            return wynik;
    }
};

