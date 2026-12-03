#include "ligne_commande.hpp"

#include <sstream>
#include <stdexcept>

using namespace cli;

void verifier(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    std::ostringstream sortie;
    Parsing parsing({"Images", false}, sortie);
    // Chaque action ajoute une entrée à cette liste pour rendre visible son ordre d’exécution.
    Arguments trace;
    parsing.ajouter(std::make_unique<Commande>(
        "--taille", Arguments{"-t"}, 2, "Dimensions", true, Moment::differe,
        [&](const Arguments& args) { trace.push_back(args.at(0) + "x" + args.at(1)); }));
    parsing.ajouter(std::make_unique<Commande>(
        "--info", Arguments{}, 0, "Information", false, Moment::immediat,
        [&](const Arguments&) { trace.push_back("info"); }));

    // --info apparaît entre deux commandes différées et doit s’exécuter en premier.
    parsing.analyser("test", {"-t", "1", "2", "--info", "--taille", "3", "4", "a", "b"});
    verifier(trace == Arguments{"info", "1x2", "3x4"}, "Ordre ou arguments incorrects");
    verifier(parsing.cibles() == Arguments{"a", "b"}, "Cibles incorrectes");
    verifier(parsing.presente("-t") && parsing.presente("--taille"), "Alias absent");

    auto erreurAttendue = [&](const Arguments& args, const std::string& fragment) {
        try {
            parsing.analyser("test", args);
        } catch (const std::invalid_argument& erreur) {
            verifier(std::string(erreur.what()).find(fragment) != std::string::npos,
                     "Diagnostic incorrect");
            return;
        }
        throw std::runtime_error("Erreur attendue");
    };
    // Une erreur en fin de ligne laisse une trace des actions immédiates déjà exécutées.
    trace.clear();
    erreurAttendue({"--info", "a"}, "obligatoire");
    verifier(trace == Arguments{"info"}, "Action immediate omise");
    erreurAttendue({"-t", "1", "2", "--inconnue"}, "inconnue");
    erreurAttendue({"-t", "1"}, "Arguments manquants");
    erreurAttendue({"-t", "1", "2"}, "Cible obligatoire");
    erreurAttendue({"a", "--info"}, "apres les cibles");
    verifier(trace == Arguments{"info"}, "Action differee avant validation");
    for (const Arguments& args : {Arguments{}, Arguments{"-h"}, Arguments{"--help"}}) {
        sortie.str("");
        verifier(parsing.analyser("test", args) == Resultat::aide, "Aide attendue");
        verifier(sortie.str().find("--taille|-t ARG1 ARG2") != std::string::npos,
                 "Usage incomplet");
    }
    Parsing facultatif({"Images", true}, sortie);
    verifier(facultatif.analyser("test", {}) == Resultat::execute, "Ligne vide valide");
}
