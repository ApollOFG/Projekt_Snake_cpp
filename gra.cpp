#include "gra.h"
#include <iostream>
#include <cstdlib> 
#include <ctime>
#include <optional>   
using namespace std;



SilnikGry::SilnikGry(int sz, int wys, PoziomTrudnosci poziom):plansza(sz,wys), gracz(sz/2, wys/2), bonus(2,2), okno(sf::VideoMode({static_cast<unsigned int>(sz * RozmiarPola), static_cast<unsigned int>(wys * RozmiarPola)}), "SNAKE") {
    srand(time(NULL));
    czyKoniec = false;
    predkoscGry = poziom;
    okno.setFramerateLimit(60);
    
    obiekt_plansza.push_back(&gracz);
    obiekt_plansza.push_back(&bonus);
}

void SilnikGry ::uruchom(){
    sf::Clock zegar;
    float czasKroku = predkoscGry / 1000000.0f;
    while(okno.isOpen() && !czyKoniec){
        obsluzWejscie();
        if (zegar.getElapsedTime().asSeconds() >= czasKroku){
            aktualizujLogike();
            zegar.restart();
        }
        rysujKlatke();
    }
    if (okno.isOpen()){
        okno.close();
    }
    cout << "\n GAME OVER \n Twój wynik to: " << wynik << "\n";  
}

void SilnikGry::obsluzWejscie(){
    while (const std::optional zdarzenie = okno.pollEvent()){
        if (zdarzenie->is<sf::Event::Closed>()){
            czyKoniec = true;
            okno.close();
        }
        if (const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>()) {
            if (klawisz->code == sf::Keyboard::Key::Up) {
                gracz.zmienKierunek({0, -1});
            }
            else if (klawisz->code == sf::Keyboard::Key::Down) {
                gracz.zmienKierunek({0, 1});
            }
            else if (klawisz->code == sf::Keyboard::Key::Left) {
                gracz.zmienKierunek({-1, 0});
            }
            else if (klawisz->code == sf::Keyboard::Key::Right) {
                gracz.zmienKierunek({1, 0});
            }
            else if (klawisz->code == sf::Keyboard::Key::Q) {
                czyKoniec = true;
                okno.close();
            }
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
    // system("clear");
    okno.clear(sf::Color(25,25,30));
    sf::RectangleShape kafelek({static_cast<float>(RozmiarPola - 2), static_cast<float>(RozmiarPola-2)});

    kafelek.setFillColor(sf::Color::Red);
    Punkt poz = bonus.getPozycja();
    kafelek.setPosition({static_cast<float>(poz.x * RozmiarPola), static_cast<float>(poz.y * RozmiarPola)});
    okno.draw(kafelek);

    kafelek.setFillColor(sf::Color::Green);
    for(const Punkt& segment : gracz.getSegmenty()){
       kafelek.setPosition({static_cast<float>(segment.x * RozmiarPola), static_cast<float>(segment.y * RozmiarPola)});
        okno.draw(kafelek); 
    }
    okno.display();
//     plansza.rysujScene(gracz, bonus);

//     cout << wynik << "\n";

//    cout << "Aktywne byty na mapie: ";
//     for (ObiektNaPlanszy* obj : obiekt_plansza) {
//         obj->rysuj(); 
//         std::cout << " ";
//     }
    // std::cout << "\n(Sterowanie: Strzalki, Wyjscie: Q)\n";

}


// bool SilnikGry::czyWcisnietoKlawisz() {
//     struct termios staryTryb, nowyTryb;
//     int znak;
//     int stareFlagi;

//     tcgetattr(STDIN_FILENO, &staryTryb);
//     nowyTryb = staryTryb;

//     nowyTryb.c_lflag &= ~(ICANON | ECHO);
//     tcsetattr (STDIN_FILENO, TCSANOW, &nowyTryb);

//     stareFlagi = fcntl(STDIN_FILENO, F_GETFL, 0);
//     fcntl(STDIN_FILENO, F_SETFL, stareFlagi | O_NONBLOCK);

//     znak = getchar();

//     tcsetattr(STDIN_FILENO, TCSANOW, &staryTryb);
//     fcntl(STDIN_FILENO, F_SETFL, stareFlagi);

//     if(znak != EOF){
//     ungetc (znak, stdin);
//     return true;
//     }
//     return false;
// }
