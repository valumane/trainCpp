#include "file.hpp"

#include <iostream>

file::file()
{
    this->first = nullptr;
    this->last = nullptr;
    this->item_count = 0;
}

file::~file()
{
    while (this->first != nullptr)
    {
        rem_first();
    }
}

void file::push(const std::string &val)
{
    liste_item *item = new liste_item(val);

    if (this->first == nullptr)
    {
        this->first = item;
        this->last = item;
    }
    else
    {
        this->last->set_next(item);
        this->last = item;
    }

    this->item_count++;
}

void file::rem_first()
{
    if (this->first == nullptr)
    {
        return;
    }

    liste_item *tmp = this->first;
    this->first = this->first->get_next();

    delete tmp;
    this->item_count--;

    if (this->first == nullptr)
    {
        this->last = nullptr;
    }
}

int file::size() const
{
    return this->item_count;
}

void file::print_file() const
{
    liste_item *current = this->first;

    while (current != nullptr)
    {
        std::cout << current->get_value();
        current = current->get_next();
    }
}
