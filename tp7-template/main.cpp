#include "mllist.hpp"
#include <cassert>

int main()
{
    // Chaque ajout se fait en tête. On obtient successivement [2], [1, 2] puis [2, 1, 2].
    const mllist<int> ml = mllist<int>(2) + 1 + 2;
    mllist<int> vide;
    assert(vide.begin() == vide.end());
    auto position = ml.begin();
    assert(position == ml.begin());
    // Après position++, ancien désigne encore le premier 2 et position désigne le 1.
    [[maybe_unused]] const auto ancien = position++;
    assert(*ancien == 2 && *position == 1 && ancien != position);

    ml.print();
    std::cout << "taille:" << (ml).length() << std::endl;

    (ml - 2).print(); // Affiche [ 1 ]. Les boucles suivantes parcourent encore la liste d'origine.

    for (mllist<int>::it a = ml.begin(); a != ml.end(); a++)
    {
        int e = *a;
        std::cout << e;
    }

    std::cout << std::endl;

    // Cette boucle utilise implicitement begin(), end(), !=, * et ++.
    for (int i : ml)
    {
        std::cout << i;
    }
}
