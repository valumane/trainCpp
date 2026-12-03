#include "ligne_commande.hpp"

#include <algorithm>
#include <ostream>
#include <set>
#include <stdexcept>
#include <utility>

namespace cli {
namespace {

class Aide final : public Commande {
public:
    Aide() : Commande("--help", {"-h"}, 0, "Afficher cette aide", false,
                      Moment::immediat, {}) {}

    // Même via un pointeur vers Commande, un appel virtuel sur un objet Aide
    // exécute cette méthode. Le parseur lui fournit la liste des options à décrire.
    void executer(const Arguments&, const Parsing& parsing) const override {
        parsing.afficherAide();
    }
};

bool estOption(const std::string& mot) {
    return !mot.empty() && mot.front() == '-';
}

} // namespace

Commande::Commande(std::string nom, Arguments alias, std::size_t arite,
                   std::string description, bool obligatoire, Moment moment, Action action)
    : nom(std::move(nom)), alias(std::move(alias)), arite(arite),
      description(std::move(description)), obligatoire(obligatoire),
      moment(moment), action_(std::move(action)) {}

void Commande::executer(const Arguments& arguments, const Parsing&) const {
    if (action_) action_(arguments);
}

bool Commande::reconnait(const std::string& option) const {
    return nom == option || std::find(alias.begin(), alias.end(), option) != alias.end();
}

Parsing::Parsing(Cibles cibles, std::ostream& sortie)
    : specification_(std::move(cibles)), sortie_(sortie) {
    ajouter(std::make_unique<Aide>());
}

const Commande* Parsing::chercher(const std::string& option) const {
    for (const auto& commande : commandes_) {
        if (commande->reconnait(option)) return commande.get();
    }
    return nullptr;
}

void Parsing::ajouter(std::unique_ptr<Commande> commande) {
    if (!commande) throw std::invalid_argument("Commande absente");
    Arguments noms = commande->alias;
    noms.push_back(commande->nom);
    // chercher() détecte les noms déjà enregistrés. Cet ensemble détecte aussi
    // un alias répété dans la commande en cours d’ajout.
    std::set<std::string> uniques;
    for (const auto& nom : noms) {
        if (!estOption(nom) || chercher(nom) || !uniques.insert(nom).second)
            throw std::invalid_argument("Nom d'option invalide ou duplique : " + nom);
    }
    commandes_.push_back(std::move(commande));
}

bool Parsing::presente(const std::string& option) const {
    const auto* commande = chercher(option);
    return commande && std::find(presentes_.begin(), presentes_.end(), commande->nom)
                       != presentes_.end();
}

Resultat Parsing::analyser(std::string programme, const Arguments& arguments) {
    programme_ = std::move(programme);
    // Le même parseur peut analyser plusieurs lignes avec les mêmes commandes.
    presentes_.clear();
    cibles_.clear();
    std::vector<std::pair<const Commande*, Arguments>> differees;

    for (std::size_t i = 0; i < arguments.size();) {
        const auto& mot = arguments[i++];
        if (!estOption(mot)) {
            cibles_.push_back(mot);
            continue;
        }
        if (!cibles_.empty())
            throw std::invalid_argument("Option apres les cibles : " + mot);
        const auto* commande = chercher(mot);
        if (!commande) throw std::invalid_argument("Option inconnue : " + mot);
        if (commande->arite > arguments.size() - i)
            throw std::invalid_argument("Arguments manquants pour " + mot);

        // i désigne le premier mot après l’option. Pour « -g 1024 768 »,
        // une arité de 2 consomme les deux dimensions avant de reprendre la boucle.
        Arguments valeurs(arguments.begin() + i, arguments.begin() + i + commande->arite);
        i += commande->arite;
        // On garde le nom officiel même si l’utilisateur a saisi un alias.
        presentes_.push_back(commande->nom);
        if (commande->moment == Moment::immediat) {
            commande->executer(valeurs, *this);
            if (commande->nom == "--help") return Resultat::aide;
        } else {
            // Chaque occurrence conserve ses propres valeurs, même si l’option se répète.
            differees.emplace_back(commande, std::move(valeurs));
        }
    }

    // Une ligne vide qui omet un élément obligatoire déclenche l’aide.
    // Si la saisie a déjà commencé, on indique précisément ce qui manque.
    auto signalerManque = [&](const std::string& message) {
        if (!arguments.empty()) throw std::invalid_argument(message);
        afficherAide();
        return Resultat::aide;
    };
    for (const auto& commande : commandes_) {
        if (commande->obligatoire && !presente(commande->nom))
            return signalerManque("Option obligatoire absente : " + commande->nom);
    }
    if (!specification_.videAutorise && cibles_.empty())
        return signalerManque("Cible obligatoire absente");

    // La ligne est valide. Le vecteur restitue les actions différées dans l’ordre de saisie.
    for (const auto& [commande, valeurs] : differees)
        commande->executer(valeurs, *this);
    return Resultat::execute;
}

void Parsing::afficherAide() const {
    sortie_ << "Usage : " << programme_;
    for (const auto& commande : commandes_) {
        sortie_ << ' ';
        if (!commande->obligatoire) sortie_ << '[';
        sortie_ << commande->nom;
        for (const auto& alias : commande->alias) sortie_ << '|' << alias;
        for (std::size_t i = 0; i < commande->arite; ++i) sortie_ << " ARG" << i + 1;
        if (!commande->obligatoire) sortie_ << ']';
    }
    sortie_ << (specification_.videAutorise ? " CIBLES*\n" : " CIBLES+\n")
            << "CIBLES : " << specification_.description << "\nOptions :\n";
    for (const auto& commande : commandes_)
        sortie_ << "  " << commande->nom << " : " << commande->description << '\n';
}

} // namespace cli
