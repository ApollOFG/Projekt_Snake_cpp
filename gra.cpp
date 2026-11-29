#include "gra.h"
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdlib> 
#include <ctime>   
#include <unistd.h>
using namespace std;



SilnikGry::SilnikGry(int sz, int wys, PoziomTrudnosci poziom):plansza(sz,wys), gracz(sz/2, wys/2), bonus(2,2) {
    srand(time(NULL));
    czyKoniec = false;
    predkoscGry = poziom;
    
    obiekt_plansza.push_back(&gracz);
    obiekt_plansza.push_back(&bonus);
}

void SilnikGry ::uruchom(){
    while(!czyKoniec){
        obsluzWejscie();
        aktualizujLogike();
        rysujKlatke();
        usleep(predkoscGry);
    }
    cout << "\n GAME OVER \n Twój wynik to: " << wynik << "\n";  
}

void SilnikGry::obsluzWejscie(){
    if (czyWcisnietoKlawisz()){
        char klawisz = getchar();
        if (klawisz == '\033'){
            if(czyWcisnietoKlawisz() && getchar() == '['){
                if (czyWcisnietoKlawisz()){
                    char strzalka = getchar();
                    switch (strzalka)
                    {
                    case 'A':{
                        gracz.zmienKierunek({0,-1});
                        break;
                    }
                    case 'B':{
                        gracz.zmienKierunek({0,1});
                        break;
                    }
                    case 'C':{
                        gracz.zmienKierunek({1,0});
                        break;
                    }
                    case 'D':{
                        gracz.zmienKierunek({-1,0});
                        break;
                    }
                    } 
                }
            }
        }
        else if(klawisz == 'q' || klawisz == 'Q'){
            czyKoniec = true;
        }
    }
}

void SilnikGry::aktualizujLogike(){
    gracz.jedz();
    if(plansza.czyPozaArena(gracz.getGlowa()) || gracz.czyZderzenieZeSoba()){
        czyKoniec = true;
        return;
    }
    if (gracz.getGlowa() == bonus.getPozycja()){
        wynik.dodajPunkty(1);
        gracz.dodajSegment();
        bonus.zmienPozycje(plansza.getSzerokosc(), plansza.getWysokosc());
    }
}

void SilnikGry::rysujKlatke(){
    system("clear");
    plansza.rysujScene(gracz, bonus);

    cout << wynik << "\n";

   cout << "Aktywne byty na mapie: ";
    for (ObiektNaPlanszy* obj : obiekt_plansza) {
        obj->rysuj(); 
        std::cout << " ";
    }
    std::cout << "\n(Sterowanie: Strzalki, Wyjscie: Q)\n";

}


bool SilnikGry::czyWcisnietoKlawisz() {
    struct termios staryTryb, nowyTryb;
    int znak;
    int stareFlagi;

    tcgetattr(STDIN_FILENO, &staryTryb);
    nowyTryb = staryTryb;

    nowyTryb.c_lflag &= ~(ICANON | ECHO);
    tcsetattr (STDIN_FILENO, TCSANOW, &nowyTryb);

    stareFlagi = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, stareFlagi | O_NONBLOCK);

    znak = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &staryTryb);
    fcntl(STDIN_FILENO, F_SETFL, stareFlagi);

    if(znak != EOF){
    ungetc (znak, stdin);
    return true;
    }
    return false;
}
