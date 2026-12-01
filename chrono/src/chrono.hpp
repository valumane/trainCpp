#include <chrono>
#include <cstddef>
#include <cstdio>
#include <iostream>
#include <thread>

class chrono
{
private:
    using Horloge = std::chrono::steady_clock;
    Horloge::time_point start{};
    Horloge::time_point end{};

public:
    chrono() = default;

    void wait(int secondes)
    {
        std::this_thread::sleep_for(std::chrono::seconds(secondes));
    }
    void _start()
    {
        start = Horloge::now();
    }

    void _end()
    {
        end = Horloge::now();
    }

    void showTime() const
    {
        char texte[32];
        if (showTime(texte, sizeof texte))
            std::cerr << "Duree : " << texte << '\n';
    }

    char* showTime(char* texte, std::size_t capacite) const
    {
        if (texte == nullptr || capacite == 0)
            return nullptr;

        const auto duree = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        const int taille = std::snprintf(texte, capacite, "%lld ms", static_cast<long long>(duree.count()));
        if (taille < 0 || static_cast<std::size_t>(taille) >= capacite)
            return nullptr;
        return texte;
    }
};
