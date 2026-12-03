
#pragma once
#include "Planete.h" //dépend si déjà inclut dans graphe
#include "Vaisseau.h" //à revérifier, peut-être inclut dans graphe mais jpense pas
#include "Graphe.h" //à revérifier, très surement que oui
#include <fstream>
#include <vector> //dépend si déjà inclut dans graphe

class PlateauDeJeu {
    /*
    attributs...
    imo : un vecteur (ou autre structure de données) de planetes et un vecteur (ou autre structure de données) de vaisseaux
    */
    std::vector<Vaisseau> vaisseaux;
    std::vector<Planete> planetes;
    std::vector<std::string> conflits; //faut stocker les conflits d'une manière ou d'une autre parce qu'on doit les afficher avec la méthode afficherPlanetesVaisseauxConflits, pourrait être une map mais ça occuperait plus d'espace nan ?
    void ajouterVaisseau(const Vaisseau& nouveauVaisseau); //en privé car sera seulement utilisé par chargerVaisseaux
    void ajouterPlanete(const Planete& nouvellePlanete); //en privé car sera seulement utilisé par chargerPlanetes

public:
    PlateauDeJeu() = default; //je crois, ça dépend des attributs
    ~PlateauDeJeu(); //ça aussi ça dépend des attributs
    void chargerPlanetes(std::ifstream& is);
    void chargerVaisseaux(std::ifstream& is);
    bool existeChemin(const std::string& vaisseau, const std::string& planete1, const std::string& planete2); //j'ai l'impression que pour cette méthode là on pourrait ne pas passer par PlateauDeJeu et donc passer du main à graphe directement.
    //s'il y a un conflit on ne considère pu ça comme une route ?
    void afficherCheminPlusCourt(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void afficherCheminMoinsDispendieux(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void appliquerConflit(const std::string& nation1, const std::string& nation2);
    void afficherSecteurs(const std::string& vaisseau, std::fstream& os) const;
    void afficherPlanetesVaisseauxConflits(); //pourrait aussi etre appelée afficherTout()
};