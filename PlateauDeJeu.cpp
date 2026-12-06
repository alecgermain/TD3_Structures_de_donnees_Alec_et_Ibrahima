
#include "PlateauDeJeu.h"


PlateauDeJeu::~PlateauDeJeu() {} //en fait il est default ?

void PlateauDeJeu::ajouterVaisseau(const Vaisseau& nouveauVaisseau) {
    vaisseaux.push_back(nouveauVaisseau);
}

void PlateauDeJeu::ajouterPlanete(const Planete& nouvellePlanete) {
    planetes.push_back(nouvellePlanete);
    grapheDePlanetes.ajouterElement(nouvellePlanete);
}

void PlateauDeJeu::chargerPlanetes(std::ifstream& is) {

}

void PlateauDeJeu::chargerVaisseaux(std::ifstream& is) {

}

//j'ai l'impression que pour cette méthode là on pourrait ne pas passer par PlateauDeJeu et donc passer du main à graphe directement.
bool PlateauDeJeu::existeChemin(const std::string& vaisseau, const std::string& planete1, const std::string& planete2) {

}

void PlateauDeJeu::afficherCheminPlusCourt(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os) const {

}

void PlateauDeJeu::afficherCheminMoinsDispendieux(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os) const {

}

void PlateauDeJeu::appliquerConflit(const std::string& nation1, const std::string& nation2) {
    //verifier si les nations sont bien correspondantes a des planetes du jeu
    //partie des changements dans le graphe...
    conflits += nation1 + " et " + nation2 + "\n";
}

void PlateauDeJeu::afficherSecteurs(const std::string& vaisseau, std::fstream& os) const {

}

void PlateauDeJeu::afficherPlanetesVaisseauxConflits() const {
    std::cout << "Planètes : \n";
    for (const Planete& planete : planetes) {
        planete.afficherInfos();
    }
    std::cout << "Vaisseaux : \n";
    for (const Vaisseau& vaisseau : vaisseaux) {
        vaisseau.afficherInfos();
    }
    std::cout << "Conflits : \n" << conflits;
}