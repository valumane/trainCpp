#pragma once

#include <cstddef>
#include <iostream>
#include <utility>

template <typename T>
class mllist
{
private:
    T car;          // Valeur en tête, utilisée seulement si la liste contient un élément.
    mllist<T> *cdr; // Suite possédée par ce maillon. nullptr marque la fin de la chaîne.
    bool vide;      // Distingue la liste vide d'une liste à un élément, où cdr vaut aussi nullptr.

public:
    mllist() : car(), cdr(nullptr), vide(true)
    {
    }

    // Construit une nouvelle tête avec sa propre copie de la suite.
    mllist(const T &valeur, const mllist *suite = nullptr)
        : car(valeur),
          cdr(suite && !suite->vide ? new mllist(*suite) : nullptr),
          vide(false)
    {
    }

    // La copie de cdr appelle à nouveau ce constructeur, jusqu'au dernier maillon.
    mllist(const mllist &autre)
        : car(autre.car),
          cdr(autre.cdr ? new mllist(*autre.cdr) : nullptr),
          vide(autre.vide)
    {
    }

    mllist(mllist &&autre)
        : car(std::move(autre.car)), cdr(autre.cdr), vide(autre.vide)
    {
        // La nouvelle liste possède désormais la suite. On la détache de la source
        // pour que le destructeur de la source puisse s'exécuter sans la libérer.
        autre.cdr = nullptr;
        autre.vide = true;
    }

    mllist &operator=(const mllist &) = delete;

    ~mllist()
    {
        delete cdr; // Le destructeur du maillon suivant libère à son tour sa propre suite.
    }

    mllist operator+(const T &valeur) const
    {
        return mllist(valeur, this); // La valeur devient la tête et la liste courante fournit la suite.
    }

    mllist operator-(const T &valeur) const;

    bool search(const T &valeur) const
    {
        const mllist *current = this;
        while (current != nullptr && !current->vide)
        {
            if (current->car == valeur)
                return true;
            current = current->cdr;
        }
        return false;
    }

    std::size_t length() const
    {
        std::size_t taille = 0;
        const mllist *current = this;
        while (current != nullptr && !current->vide)
        {
            ++taille;
            current = current->cdr;
        }
        return taille;
    }

    void print() const
    {
        std::cout << "[ ";
        const mllist *current = this;
        while (current != nullptr && !current->vide)
        {
            std::cout << current->car << ' ';
            current = current->cdr;
        }
        std::cout << "]\n";
    }

    // Exercice 3. L'itérateur mémorise une position et donne accès aux éléments en lecture seule.

    class it
    {
    private:
        const mllist *current;

    public:
        it(const mllist *position) : current(position) {}

        const T &operator*() const
        {
            return current->car;
        }

        // Les comparaisons portent sur les adresses. Deux maillons peuvent contenir la même valeur.
        bool operator!=(const it &e) const
        {
            return current != e.current;
        }

        bool operator==(const it &e) const
        {
            return current == e.current;
        }

        it &operator++()
        {
            current = current->cdr;
            return *this;
        }

        // Le paramètre int distingue la forme postfixée (position++).
        // On garde une copie de la position à renvoyer avant d'avancer l'itérateur courant.
        it operator++(int)
        {
            it ancien = *this;
            ++(*this);
            return ancien;
        }
    };

    it begin() const
    {
        return it(vide ? nullptr : this); // Sur une liste vide, le parcours commence déjà à end().
    }

    it end() const
    {
        return it(nullptr);
    }

};

template <typename T>
mllist<T> mllist<T>::operator-(const T &valeur) const
{
    if (vide)
        return mllist();

    // On retire d'abord toutes les occurrences dans la suite.
    // Si la tête doit aussi disparaître, la suite filtrée suffit.
    mllist suite = cdr ? *cdr - valeur : mllist();
    if (car == valeur)
        return suite;

    // On conserve cette tête et on y rattache la suite filtrée par déplacement.
    mllist resultat(car);
    if (!suite.vide)
        resultat.cdr = new mllist(std::move(suite));
    return resultat;
}
