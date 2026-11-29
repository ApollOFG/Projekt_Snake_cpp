#include "gra.h"
#include <iostream>
#include <stdexcept>

int main(){
    try{
        SilnikGry gra(20,15);
        gra.uruchom();

    }
    catch (const std::exception& blad) {
        std::cerr << "Wystapil blad krytyczny: " << blad.what() << "\n";
        return 1;
    }

    return 0;
}