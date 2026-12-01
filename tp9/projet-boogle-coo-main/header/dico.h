#pragma once

#include <fstream>
#include <iostream>
#include <string>

template <typename T, int N>
class ltree
{
private:
    ltree<T, N> *fils[N]{};
    bool endw = false;

public:
    ltree();

    ~ltree()
    {
        for (auto *child : fils)
            delete child;
    }

    ltree(const ltree &) = delete;
    ltree &operator=(const ltree &) = delete;

    bool add(const std::string &word)
    {
        if (word.empty())
            return false;

        for (char letter : word)
        {
            if (letter < 'a' || letter > 'z' || letter - 'a' >= N)
                return false;
        }

        ltree<T, N> *current = this;
        std::string::size_type i = 0;
        while (i < word.size())
        {
            int indice = word[i] - 'a';

            if (current->fils[indice] == nullptr)
            {
                current->fils[indice] = new ltree<T, N>();
            }

            current = current->fils[indice];
            ++i;
        }

        if (current->endw)
        {
            return false;
        }

        current->endw = true;
        return true;
    }

    bool contains(const std::string &word) const
    {

        const ltree<T, N> *current = this;
        int i = 0;

        while (i < word.size())
        {
            char letter = word[i];
            int indice = letter - 'a';

            if(letter <'a' || letter > 'z' || indice >= N){
                return false;
            }

            current = current->fils[indice];

            if(current == nullptr){
                return false;
            }

            ++i;
        }
        return current->endw;
    }
    
    void loadDico()
    {
        std::ifstream dicoFile("../dico_FRUTF.txt");
        std::string line;
        std::cout << "load dico..." << std::endl;

        if (!dicoFile)
        {
            std::cerr << "Impossible d’ouvrir ../dico_FRUTF.txt" << std::endl;
            return;
        }

        while (std::getline(dicoFile, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            this->add(line);
        }

        std::cout << "dico loaded" << std::endl;
    }


    
    
};
