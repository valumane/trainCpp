#include <iostream>
#include "liste.h"

int main()
{
    liste l;
    l.add(3);
    std::cout << l.get(0) << '\n'; // affiche 3
    l.clear();
    std::cout << l.size() << '\n'; // affiche 0
}