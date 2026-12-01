#include "../header/grid.h"
#include <cstdlib>
#include <iostream>

grid::grid(int size):_size(size),_charArray(new char[size*size]){
    initGrid();

}

void grid::initGrid(){
    std::srand(std::time(nullptr));
    for(int i=0;i<_size;i++){
        for(int j=0;j<_size;j++){
            int value = std::rand()%26;
            _charArray[i*_size+j]=(char)((int)'a'+value);
        }
    }
}

grid::grid(const grid& cpy):_size(cpy._size),_charArray(new char[_size*_size]){
    for(int i=0;i<_size*_size;i++){
        _charArray[i]=cpy._charArray[i];
    }
}
grid::~grid(){
    delete[] _charArray;
}


grid& grid::operator=(const grid& cpy){
    if(&cpy!=this){
        delete[] _charArray;
        _size = cpy._size;
        _charArray=new char[_size*_size];
         for(int i=0;i<_size*_size;i++){
            _charArray[i]=cpy._charArray[i];
        }
    }

    return *this;
}

void grid::addWord(int col,int line,std::string& word,char*& searchGrid,std::set<std::string>& wordSet,const ltree<char,26>& dico){

    int pos = col+line*_size;
    //std::cout<<"[grid : addword]essai de col : "<<col<<" | line : "<< line<<std::endl;
    if(searchGrid[pos]!=0){
        char* tmpGrid = new char[_size*_size];
        for(int i=0;i<_size*_size;i++){
            tmpGrid[i]=searchGrid[i];
        }

        std::string newWord = word+tmpGrid[pos];

        if(dico.contains(newWord) && newWord.length()>2){
            wordSet.insert(newWord);
        }

        tmpGrid[pos]=0;

        //std::cout<<"[grid : addWord]rajout des mots dirrections orthogonals"<<std::endl;
        if(col+1<_size && tmpGrid[pos+1]!=0)addWord(col+1,line,newWord,tmpGrid,wordSet,dico);
        if(col-1>=0&& tmpGrid[pos-1]!=0)addWord(col-1,line,newWord,tmpGrid,wordSet,dico);
        if(line+1<_size && tmpGrid[pos+_size]!=0)addWord(col,line+1,newWord,tmpGrid,wordSet,dico);
        if(line-1>=0 && tmpGrid[pos-_size]!=0)addWord(col,line-1,newWord,tmpGrid,wordSet,dico);

        //std::cout<<"[grid : addWord]rajout des mots dirrections diagonale"<<std::endl;
        if(col+1<_size && line+1<_size && tmpGrid[pos+_size+1]!=0)addWord(col+1,line+1,newWord,tmpGrid,wordSet,dico);
        if(col-1>=0 && line-1>=0 && tmpGrid[pos-_size-1]!=0)addWord(col-1,line-1,newWord,tmpGrid,wordSet,dico);
        if(col-1>=0 && line+1<_size && tmpGrid[pos+_size-1]!=0)addWord(col-1,line+1,newWord,tmpGrid,wordSet,dico);
        if(col+1<_size && line-1>=0 && tmpGrid[pos-_size+1]!=0)addWord(col+1,line-1,newWord,tmpGrid,wordSet,dico);

        delete[] tmpGrid;
    }
    
}

std::set<std::string> grid::extractWords(){
    std::set<std::string> wordList;
    std::string start = "";

    ltree<char,26> dico;
    dico.loadDico();

    std::cout<<"début extraction"<<std::endl;
    for(int i=0;i<_size*_size;i++){
        //std::cout<<"[extractWords]starting from position (col : "<<i%4<<"line : "<<i/4<<")"<<std::endl; 
        addWord(i%4,i/4,start,_charArray,wordList,dico);
    }
    return wordList;
}

void grid::printGrid(){
    std::cout<<"grille : "<<std::endl;
    for(int i=0;i<_size;i++){
        for(int j=0;j<_size;j++){
            std::cout<<_charArray[j+i*4]<<";";
        }
        std::cout<<std::endl;
    }
}