#ifndef FIBO_H
#define FIBO_H

#include <stdio.h>
#include <stdint.h>

typedef unsigned long long ull;

// LES TESTS SONT EN C++ MAIS LE CODE EST EN C, DONC IL FAUT DIRE 
// AU COMPILATEUR C++ DE NE PAS DEFORMER LES NOMS DES FONCTIONS C
#ifdef __cplusplus
extern "C" {
#endif

ull fibo(int n);


#ifdef FIBOEXE_RECURSIVE
ull fibo_recursive(int n);
#endif


// ON N'OUBLIE PAS DE FERMER LE BLOC EXTERN "C" SI ON EST EN C++
#ifdef __cplusplus
}
#endif

#endif