# Compiler Hello World

Depuis le dossier `trainCpp`, entre dans le projet avec `cd projet-vide`. Choisis ensuite l'une des deux méthodes.

## Avec g++

```bash
g++ main.cpp -o main.out
./main.out
```

Cette commande suffit car `main.cpp` utilise seulement le message défini dans `exemple.h`. Le fichier `exemple.c` est prévu pour tes futures fonctions C.

## Avec CMake

```bash
cmake -S . -B build
cmake --build build
./build/hello
```

La première commande prépare le dossier `build`. La deuxième compile `main.cpp` et `exemple.c`. La troisième lance le programme, qui affiche `Hello World`.

Après une modification du code, relance `cmake --build build`, puis `./build/hello`.
