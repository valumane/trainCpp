#ifndef LISTE_ITEM_HPP
#define LISTE_ITEM_HPP

#include <string>

class liste_item
{
private:
    std::string value;
    liste_item *next;

public:
    liste_item(const std::string &val);

    const std::string &get_value() const;
    liste_item *get_next() const;

    void set_value(const std::string &val);
    void set_next(liste_item *next);
};

#endif
