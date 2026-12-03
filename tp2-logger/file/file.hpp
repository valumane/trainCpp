#ifndef FILE_HPP
#define FILE_HPP

#include <string>
#include "liste_item.hpp"

class file
{
private:
    liste_item *first;
    liste_item *last;
    int item_count;

public:
    file();
    ~file();

    file(const file &) = delete;
    file &operator=(const file &) = delete;

    void push(const std::string &val);
    void rem_first();

    int size() const;
    void print_file() const;
};

#endif
