
#pragma once
#include "Planete.h" //à revérifier
#include "Vaisseau.h" //à revérifier
#include "Graphe.h" //à revérifier
#include <fstream>

class PlateauDeJeu {
    /*
    attributs...
    imo : un vecteur (ou autre structure de données) de planetes et un vecteur (ou autre structure de données) de vaisseaux
    */
    void ajouterVaisseau(const Vaisseau& nouveauVaisseau); //en privé car sera seulement utilisé par chargerVaisseaux
    void ajouterPlanete(const Planete& nouvellePlanete); //en privé car sera seulement utilisé par chargerPlanetes

public:
    PlateauDeJeu() = default; //je crois, ça dépend des attributs
    ~PlateauDeJeu(); //ça aussi ça dépend des attributs
    void chargerPlanetes(std::ifstream& is);
    void chargerVaisseaux(std::ifstream& is);
    bool existeChemin(const std::string& vaisseau, const std::string& planete1, const std::string& planete2); //ou trouverChemin
    //s'il y a un conflit on ne considère pu ça comme une route ?
    void afficherCheminPlusCourt(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void afficherCheminMoinsDispendieux(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void appliquerConflit(const std::string& nation1, const std::string& nation2);
    void afficherSecteurs(const std::string& vaisseau, std::fstream& os);
    void afficherPlanetesVaisseauxConflits(); //pourrait aussi etre appelée afficherTout()
};