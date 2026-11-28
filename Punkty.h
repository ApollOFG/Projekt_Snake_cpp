#pragma once
#include <iostream>

class Punkty {
    private:
        int liczPunktow;
    public:
        Punkty();
        void dodajPunkty (int ilosc);
        int getPunkty() const;
        
        friend std::ostream& operator<<(std::ostream& os, const Punkty& p);
    
};