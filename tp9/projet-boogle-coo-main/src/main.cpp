#include <fstream>
#include <iostream>
#include "../header/grid.h" 
#include "../header/dico.h"

int main()
{
    
    grid grid(4);


    std::cout<<"liste de mot : "<<std::endl;
    time_t start;
    std::time(&start);
    std::set<std::string> wordList = grid.extractWords();
    /*for(std::string word : wordList){
        std::cout<<word<<"|";
    }*/
    time_t end;
    std::time(&end);
    std::cout<<"calcul fait en "<<end-start<<" secondes"<<std::endl;
    std::cout<<"nombre de mots trouvé : "<<wordList.size() <<"|dans la grille :"<<std::endl;
    
    for(std::string word : wordList){
        std::cout<<word<<std::endl;
    }

    grid.printGrid();



}