#include "ligne_commande.hpp"

#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    using namespace cli;
    // false impose au moins un fichier cible. L’aide sera écrite sur la sortie standard.
    Parsing parsing({"Fichiers image a traiter", false}, std::cout);
    // Pour « -g 1024 768 photo.png », la fonction reçoit « 1024 » et « 768 ».
    // Le parseur conserve « photo.png » parmi les cibles.
    parsing.ajouter(std::make_unique<Commande>(
        "--geometry", Arguments{"-g"}, 2, "Indiquer la largeur et la hauteur",
        false, Moment::differe, [](const Arguments& valeurs) {
            std::cout << "Dimensions : " << valeurs[0] << " x " << valeurs[1] << '\n';
        }));
    try {
        if (parsing.analyser(argv[0], Arguments(argv + 1, argv + argc)) == Resultat::execute)
            for (const auto& fichier : parsing.cibles()) std::cout << fichier << '\n';
    } catch (const std::invalid_argument& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }
}
