#include "gra.h"
#include <iostream>
#include <stdexcept>
using namespace std;
int main(){
    int pozim;
    cout << "Wybierz poziom gry 1(łatwy) - 3(trudny)" << endl;
    cin >> pozim;
    
    try{  
        PoziomTrudnosci poziom;
        switch (pozim)
        {
        case 1:
            poziom = WOLNY;
            break;
        case 2:
            poziom = NORMALNY;
            break;
        case 3:
            poziom=SZYBKI;
            break;
        
        default:
            throw std::invalid_argument("Nieprawidlowy wybor! Podaj liczbe od 1 do 3.");
        }


        SilnikGry gra(35,35, poziom);
        gra.uruchom();

    }
    catch (const std::exception& blad) {
        std::cerr << "Wystapil blad krytyczny: " << blad.what() << "\n";
        return 1;
    }

    return 0;
}