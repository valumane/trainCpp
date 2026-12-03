#include <stdexcept>
#pragma once
#include "list_item.h"

class list_item;

class liste
{
private:
    list_item *tete = nullptr;

public:
    liste() = default;
    ~liste() { clear(); }
    void add(int val);
    int size() const;
    int get(int i) const;
    void clear();

    liste(const liste &) = delete;
    liste &operator=(const liste &) = delete;
};

void liste::add(int val)
{
    if (this->tete == nullptr)
    {
        this->tete = new list_item(val);
    }
    else
    {
        this->tete->add(val);
    }
}

int liste::size() const
{
    if (this->tete == nullptr)
    {
        return 0;
    }
    else
    {
        return this->tete->size();
    }
}

void liste::clear()
{
    while (tete != nullptr)
    {
        list_item *ancien = tete;
        tete = tete->next();
        delete ancien;
    }
}

int liste::get(int i) const
{
    if (i < 0 || i >= size())
    {
        throw std::out_of_range("Indice hors de la liste");
    }
    return tete->get(i);
}