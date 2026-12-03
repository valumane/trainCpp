#pragma once

#include "scal.h"
#include <stdexcept>
#include <iostream>
#include <utility>

class vect
{
private:
    int dim;
    scal *coef;

public:
    vect(int dim) : dim(dim), coef(new scal[dim]{}) {}

    template <typename T, int N>
    explicit vect(const T (&coefs)[N]) : vect(N)
    {
        for (int i = 0; i < dim; ++i)
        {
            coef[i] = coefs[i];
        }
    }

    vect(const vect &autre) : vect(autre.dim)
    {
        for (int i = 0; i < dim; ++i)
        {
            coef[i] = autre.coef[i];
        }
    }

    ~vect() { delete[] coef; }

    vect operator+(const vect &autre) const;
    vect operator-(const vect &autre) const;
    scal operator*(const vect &autre) const;
    vect operator^(const vect &autre) const;
    scal operator[](int i) const;
    void printvect() const;
    vect &operator+=(const vect &b);
    vect &operator++();
    bool operator==(const vect &b) const;
    // friend permet à ces fonctions libres d'accéder aux membres privés dim et coef.
    friend std::ostream &operator<<(std::ostream &os, const vect &v);
    friend std::istream &operator>>(std::istream &is, vect &v);
};

inline std::ostream &operator<<(std::ostream &os, const vect &v)
{
    // On écrit la dimension en premier pour savoir combien de coefficients relire.
    // Par exemple, le vecteur [10, 20, 30] s'écrit « 3 10 20 30 ».
    os << v.dim;
    for (int i = 0; i < v.dim; ++i)
        os << ' ' << v.coef[i];
    return os; // Renvoyer le même flux permet d'enchaîner les écritures (os << a << b).
}

inline std::istream &operator>>(std::istream &is, vect &v)
{
    int dim;
    is >> dim;

    // On remplit un vecteur temporaire pour préserver v si un coefficient manque.
    vect lu(dim);
    for (int i = 0; i < dim; ++i)
    {
        is >> lu.coef[i]; 
    }

    // La lecture a réussi. v récupère le tableau lu et sa dimension.
    // En fin de fonction, le destructeur de lu libère l'ancien tableau de v.
    std::swap(v.coef, lu.coef);
    std::swap(v.dim, lu.dim);
    // Le flux renvoyé permet de vérifier la réussite avec if (is >> v).
    return is;
}

vect vect::operator+(const vect &val) const
{
    if (dim != val.dim)
    {
        throw std::invalid_argument("dimensions doivent etre egales");
    }

    vect res(*this);
    for (int i = 0; i < dim; i++)
    {
        res.coef[i] += val.coef[i];
    }

    return res;
}

vect vect::operator-(const vect &val) const
{
    if (dim != val.dim)
    {
        throw std::invalid_argument("dimensions doivent etre egales");
    }

    vect res(*this);
    for (int i = 0; i < dim; i++)
    {
        res.coef[i] -= val.coef[i];
    }

    return res;
}

scal vect::operator*(const vect &val) const
{
    if (dim != val.dim)
    {
        throw std::invalid_argument("Les dimensions doivent être égales");
    }

    scal somme = 0;
    for (int i = 0; i < dim; i++)
    {
        somme += coef[i] * val.coef[i];
    }
    return somme;
}

vect vect::operator^(const vect &autre) const
{
    if (dim != autre.dim ||
        (dim != 2 && dim != 3))
    {
        throw std::invalid_argument(
            "Le produit vectoriel exige deux vecteurs de même dimension, 2 ou 3");
    }

    const auto &a = coef;
    const auto &b = autre.coef;
    vect resultat(3); // Les trois coefficients sont initialisés à zéro.

    resultat.coef[2] = a[0] * b[1] - a[1] * b[0];
    if (dim == 3)
    {
        resultat.coef[0] = a[1] * b[2] - a[2] * b[1];
        resultat.coef[1] = a[2] * b[0] - a[0] * b[2];
    }
    return resultat;
}

scal vect::operator[](int i) const
{
    return coef[i];
}

vect &vect::operator+=(const vect &b)
{
    if (dim != b.dim)
    {
        throw std::invalid_argument("pas les meme dim");
    }

    for (int i = 0; i < dim; i++)
    {
        coef[i] += b.coef[i];
    }
    return *this;
}

vect &vect::operator++()
{
    for (int i = 0; i < dim; i++)
    {
        coef[i]++;
    }
    return *this;
}

bool vect::operator==(const vect &b) const
{
    bool tof;
    for (int i = 0; i < dim; i++)
    {
        tof = (coef[i] == b.coef[i]);
        if (!tof)
            break;
    }
    return tof;
}

void vect::printvect() const
{
    std::cout << '[';
    for (int i = 0; i < dim; ++i)
    {
        if (i > 0)
            std::cout << ", ";
        std::cout << coef[i];
    }
    std::cout << "]\n";
}