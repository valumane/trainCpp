#include <chrono>
#include <iostream>
#include <thread>
#include "chrono.hpp"


int main()
{
    Chrono c;
    c._start();
    // Pour l'exercice 4, remplace cette pause de 150 ms par le code à chronométrer.
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    c._end();
    // La mesure est terminée. Les affichages qui suivent sont en dehors de l'intervalle mesuré.
    c.showTime();
    std::cout << "helloworrld\n";
    return 0;
}
