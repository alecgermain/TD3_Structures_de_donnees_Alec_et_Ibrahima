
#include "Vaisseau.h"


Vaisseau::Vaisseau() : NomModele(""), CapaciteCarburant(0.0) {}

Vaisseau::Vaisseau(const std::string& nm, float cc) : NomModele(nm), CapaciteCarburant(cc) {}

const std::string& Vaisseau::getNomModele() const {
    return NomModele;
}

float Vaisseau::getCapaciteCarburant() const {
    return CapaciteCarburant;
}

bool Vaisseau::operator==(const Vaisseau& vaisseauComparaison) const {
    if (NomModele == vaisseauComparaison.getNomModele() && CapaciteCarburant == vaisseauComparaison.getCapaciteCarburant()) {
        return true;
    }
    return false;
}

void Vaisseau::afficherInfos() const {
    std::cout << "Modèle : " << NomModele << "\nCapacite de carburant : " << CapaciteCarburant << "\n";
    //pas sûr si c'est exactement ça. On a le choix ou c'est imposé ?
}