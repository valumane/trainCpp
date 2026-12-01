#pragma once
#include <string>
#include <set>
#include <ctime>
#include "dico.h"
class grid{
    int _size;
    char* _charArray;

    void addWord(int col,int line,std::string& word,char*& searchGrid,std::set<std::string>& wordSet,const ltree<char,26>& dico);
    void initGrid();

    public:
        grid(int size=4);
        grid(const grid& cpy);
        ~grid();

        
        void printGrid();
        grid& operator =(const grid& cpy);
        std::set<std::string> extractWords();
};