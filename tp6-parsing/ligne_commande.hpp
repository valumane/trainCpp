#pragma once

#include <cstddef>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace cli {

using Arguments = std::vector<std::string>;
enum class Moment { immediat, differe };

class Parsing;

class Commande {
public:
    // Le programme fournit cette fonction pour traiter les valeurs de l’option.
    using Action = std::function<void(const Arguments&)>;

    Commande(std::string nom, Arguments alias, std::size_t arite,
             std::string description, bool obligatoire, Moment moment, Action action);
    virtual ~Commande() = default;
    virtual void executer(const Arguments& arguments, const Parsing& parsing) const;
    bool reconnait(const std::string& option) const;

    const std::string nom;
    const Arguments alias;
    // L’arité est le nombre de mots à lire après chaque occurrence de cette option.
    const std::size_t arite;
    const std::string description;
    const bool obligatoire;
    const Moment moment;

private:
    Action action_;
};

struct Cibles {
    std::string description;
    bool videAutorise = true;
};

enum class Resultat { execute, aide };

class Parsing {
public:
    Parsing(Cibles cibles, std::ostream& sortie);
    // Le unique_ptr transfère au parseur la propriété de la commande.
    void ajouter(std::unique_ptr<Commande> commande);
    // Le nom du programme sert à afficher l’aide. Le vecteur commence à argv[1].
    Resultat analyser(std::string programme, const Arguments& arguments);
    bool presente(const std::string& option) const;
    const Arguments& cibles() const { return cibles_; }
    void afficherAide() const;

private:
    const Commande* chercher(const std::string& option) const;
    Cibles specification_;
    std::ostream& sortie_;
    std::string programme_;
    std::vector<std::unique_ptr<Commande>> commandes_;
    Arguments presentes_;
    Arguments cibles_;
};

} // namespace cli
