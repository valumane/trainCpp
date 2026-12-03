#include "liste_item.hpp"

liste_item::liste_item(const std::string &val)
{
    this->value = val;
    this->next = nullptr;
}

const std::string &liste_item::get_value() const
{
    return this->value;
}

liste_item *liste_item::get_next() const
{
    return this->next;
}

void liste_item::set_value(const std::string &val)
{
    this->value = val;
}

void liste_item::set_next(liste_item *next)
{
    this->next = next;
}
