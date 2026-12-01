# Projekt Zaliczeniowy C++ - Snake

Projekt zaliczeniowy z programowania obiektowego w języku C++, implementujący klasyczną grę Snake z interfejsem graficznym opartym na bibliotece **SFML 3** oraz trzema poziomami trudności.

---

## Architektura i zastosowane mechanizmy OOP

Projekt został zaprojektowany w architekturze modularnej- podział na pliki nagłówkowe `.h` oraz źródłowe `.cpp`, z wyraźnym oddzieleniem logiki rozgrywki od warstwy prezentacji graficznej:

* **Abstrakcja i dziedziczenie:** Klasa bazowa `ObiektNaPlanszy` definiuje chronioną pozycję (`#pozycja : Punkt`) oraz czysto wirtualną metodę `rysuj() = 0`. Dziedziczą po niej klasy reprezentujące byty na planszy: `Waz` oraz `jablko`.
* **Polimorfizm:** Klasa `SilnikGry` przechowuje wskaźniki typu bazowego w kontenerze `std::vector<ObiektNaPlanszy*> obiekt_plansza`, umożliwiając jednolitą obsługę różnych obiektów gry.
* **Kompozycja i enkapsulacja:** `SilnikGry` zarządza cyklem życia głównych komponentów gry (`Plansza`, `Waz`, `jablko`, `Punkty`). Stan wewnętrzny klas jest chroniony modyfikatorem `private` (np. `segmenty`, `kierunek`, `liczbPunktow`, `szerokosc`, `wysokosc`), a dostęp odbywa się poprzez publiczne metody oraz gettery oznaczone jako `const`.
* **Typy wyliczeniowe (`enum`):** Poziomy trudności (`WOLNY`, `NORMALNY`, `SZYBKI`) zdefiniowane są w typie `PoziomTrudnosci`, przechowującym czas opóźnienia kroku w mikrosekundach.
* **Przeciążanie operatorów:**
  * `operator==` oraz `operator+` w strukturze `Punkt` (wykrywanie kolizji węża z jabłkiem oraz obliczanie przesunięć na siatce),
  * `operator<<` w klasie `Punkty` (wygodne formatowanie i wypisywanie wyniku na strumień wyjściowy).
* **Obsługa wyjątków (`try-catch-throw`):** Mechanizm wyjątków waliduje poprawność parametrów wejściowych – m.in. minimalne wymiary areny w klasie `Plansza` (nie mniejsze niż `5x5`) oraz poprawność wyboru poziomu trudności w menu startowym (`1–3`).
* **Zarządzanie czasem i klatkami (GUI):** Zamiast blokowania wątku funkcją `usleep()`, główna pętla w `SilnikGry::uruchom()` wykorzystuje zegar `sf::Clock` do taktowania ruchów węża niezależnie od płynnego odświeżania okna (60 FPS) i obsługi zdarzeń `okno.pollEvent()`.

---

## Struktura projektu

* `main.cpp` – punkt wejścia programu, menu wyboru poziomu trudności oraz blok `try-catch` przechwytujący wyjątki.
* `gra.h` / `gra.cpp` – definicja typu `PoziomTrudnosci` oraz klasa `SilnikGry` (pętla główna, obsługa wejścia SFML, logika kolizji, renderowanie klatki).
* `ObiektNaPlanszy.h` / `.cpp` – abstrakcyjna klasa bazowa oraz struktura `Punkt` z przeciążonymi operatorami.
* `Waz.h` / `.cpp` – logika poruszania się, wzrostu segmentów oraz wykrywania kolizji z własnym ciałem.
* `jablko.h` / `.cpp` – logika obiektu bonusowego i losowania nowej pozycji na planszy.
* `plansza.h` / `.cpp` – reprezentacja wymiarów areny oraz sprawdzanie wyjścia poza granice (`czyPozaArena`).
* `Punkty.h` / `.cpp` – zliczanie punktów oraz przeciążony operator strumieniowy `<<`.

---

## Diagram klas UML

![Diagram klas UML](uml.png)

---

## Wymagania i kompilacja (Linux)

Do zbudowania projektu wymagany jest kompilator obsługujący standard **C++17** (np. `g++`) oraz biblioteka **SFML 3** (moduły `graphics`, `window`, `system`).

### Instalacja biblioteki SFML:
* **Arch Linux / CachyOS:**
  ```bash
  sudo pacman -S sfml