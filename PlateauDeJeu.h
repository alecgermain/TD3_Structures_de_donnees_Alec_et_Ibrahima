
#pragma once
#include "Planete.h" //dépend si déjà inclut dans graphe
#include "Vaisseau.h" //à revérifier, peut-être inclut dans graphe mais jpense pas
#include "Graphe.h" //à revérifier, très surement que oui
#include <fstream>
#include <map>
// #include <sstream>

struct Sommet {
    Planete planete; //faut créer explicitement element (avec le constructeur)
    Sommet *suivant;
    //on aura surement besoin de juste un des deux constructeurs mais pour l'instant je mets les deux.
    Sommet(const Planete &infoPlanete, Sommet *noeudSuivant = nullptr) : planete(infoPlanete),
        suivant(noeudSuivant) {}
    Sommet(Sommet *noeudSuivant = nullptr) : suivant(noeudSuivant) {}
    Sommet(const Sommet& noeudCopy) = delete; //Eviter la copie des noeuds evite beaucoup de problemes potentiels.
    Sommet(const Sommet&& noeudDeplacement) : planete(std::move(noeudDeplacement.planete)),
        suivant(std::move(noeudDeplacement.suivant)) {} //faire qqchose pour suivant ? // Cependant pertinent d'implementer un constructeur par deplacement pour pouvoir quand meme stocker des noeuds dans un vecteur avec push_back (push_back doit forcement utiliser un constructeur par copie ou un constructeur par deplacement)
    //Pas besoin de destructeur ?
};

class PlateauDeJeu {
    /*
    attributs...
    imo : un vecteur (ou autre structure de données) de planetes et un vecteur (ou autre structure de données) de vaisseaux
    */
    std::vector<Vaisseau> vaisseaux;
    std::vector<Planete> planetes; //en fait pas besoin ? on peut utiliser le vecteur de listes d'adjacence de graphe ?? Pour l'instant on va continuer comme ça
    std::string conflits;
    Graphe<Planete> grapheDePlanetes;
    std::string fichierPlanetesCharge;
    Vaisseau vaisseauNullPlateau = Vaisseau();
    Planete planeteNullPlateau = Planete();
    // std::vector<std::string> conflits; //faut stocker les conflits d'une manière ou d'une autre parce qu'on doit les afficher avec la méthode afficherPlanetesVaisseauxConflits, pourrait être une map mais ça occuperait plus d'espace nan ?
    void ajouterVaisseau(const Vaisseau& nouveauVaisseau); //en privé car sera seulement utilisé par chargerVaisseaux
    void ajouterPlanete(const Planete& nouvellePlanete); //en privé car sera seulement utilisé par chargerPlanetes
    const Vaisseau& trouverVaisseau(const std::string& vaisseauCherche) const;
    const Planete& trouverPlanete(const std::string& planeteCherchee) const;
    float calculerDistance(const Planete& planete1, const Planete& planete2) const;
    float calculerCout(const Planete& planete1, const Planete& planete2) const;
public:
    PlateauDeJeu() = default; //je crois, ça dépend des attributs
    ~PlateauDeJeu(); //ça aussi ça dépend des attributs
    void chargerPlanetes(std::ifstream& is, const std::string& nomFichier);
    void chargerVaisseaux(std::ifstream& is);
    bool existeChemin(const std::string& vaisseau, const std::string& planete1, const std::string& planete2); //j'ai l'impression que pour cette méthode là on pourrait ne pas passer par PlateauDeJeu et donc passer du main à graphe directement.
    //s'il y a un conflit on ne considère pu ça comme une route ?
    void afficherCheminPlusCourt(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void afficherCheminMoinsDispendieux(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void appliquerConflit(const std::string& nation1, const std::string& nation2);
    void afficherSecteurs(const std::string& vaisseau, std::fstream& os);
    void afficherPlanetesVaisseauxConflits() const; //pourrait aussi etre appelée afficherTout()
};