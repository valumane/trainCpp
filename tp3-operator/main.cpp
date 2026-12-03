#include "vect.h"
#include <sstream>

int main()
{

    vect a({1, 2, 3});
    a.printvect();

    vect b({4, 5, 6});
    b.printvect();

    vect c = a + b;
    b.printvect();

    vect d = a - b;
    d.printvect();

    int r = a * b;
    std::cout << r << "\n";

    vect f = a ^ b;
    f.printvect();

    vect ab = a;
    ab += a;
    ab.printvect();

    ++ab;
    ab.printvect();

    std::cout << ((a == a) ? "true" : "false");
    std::cout << "\n";

    std::cout << ((a == b) ? "true" : "false");
    std::cout << "\n";

    std::stringstream flux;
    flux << a;
    std::cout << "Texte écrit : " << flux.str() << '\n';

    vect copie(0);
    flux >> copie;
    std::cout << "Vecteur relu : ";
    copie.printvect();
    
    return 0;
}