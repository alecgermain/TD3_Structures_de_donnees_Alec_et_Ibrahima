
#include "Vaisseau.h"


Vaisseau::Vaisseau(const std::string& nm, float cc) : NomModele(nm), CapaciteCarburant(cc) {}

void Vaisseau::afficherInfos() const {
    std::cout << "Modèle : " << NomModele << "\nCapacite de carburant : " << CapaciteCarburant << "\n";
    //pas sûr si c'est exactement ça. On a le choix ou c'est imposé ?
}