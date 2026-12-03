#include <chrono>
#include <cstddef>
#include <cstdio>
#include <iostream>
#include <thread>

class Chrono
{
private:
    // Horloge est un nom court pour steady_clock, une horloge qui ne recule pas.
    using Horloge = std::chrono::steady_clock;
    // Un time_point représente un instant. La différence entre deux instants donne une durée.
    Horloge::time_point start{};
    Horloge::time_point end{};

public:
    Chrono() = default;

    // Met le programme en pause pendant le nombre de secondes demandé.
    void wait(int secondes)
    {
        std::this_thread::sleep_for(std::chrono::seconds(secondes));
    }

    // now() relève l'instant courant au début de l'opération.
    void _start()
    {
        start = Horloge::now();
    }

    // Un second relevé marque la fin de la même opération.
    void _end()
    {
        end = Horloge::now();
    }

    void showTime() const
    {
        char texte[32];
        // L'autre version de showTime remplit le tableau. En cas de succès, on l'affiche sur cerr.
        if (showTime(texte, sizeof texte))
            std::cerr << "Duree : " << texte << '\n';
    }

    // L'appelant fournit son tableau et sa capacité en octets, caractère final '\0' compris.
    // La fonction renvoie le début du tableau en cas de succès, ou nullptr en cas d'échec.
    char* showTime(char* texte, std::size_t capacite) const
    {
        if (texte == nullptr || capacite == 0)
            return nullptr;

        // duration_cast convertit la durée en millisecondes entières.
        const auto duree = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        const int taille = std::snprintf(texte, capacite, "%lld ms", static_cast<long long>(duree.count()));
        // snprintf renvoie la longueur nécessaire hors '\0', ou une valeur négative en cas d'erreur.
        // Si taille == capacite, il manque déjà une place pour le '\0' final.
        if (taille < 0 || static_cast<std::size_t>(taille) >= capacite)
            return nullptr;
        return texte;
    }
};
