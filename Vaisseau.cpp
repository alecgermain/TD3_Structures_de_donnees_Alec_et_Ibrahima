
#include "Vaisseau.h"


Vaisseau::Vaisseau() : NomModele(""), CapaciteCarburant(0.0), PrixDeLocation(0.0) {}

Vaisseau::Vaisseau(const std::string& nm, float cc, float pdl) : NomModele(nm), CapaciteCarburant(cc), PrixDeLocation(pdl) {}

const std::string& Vaisseau::getNomModele() const {
    return NomModele;
}

float Vaisseau::getCapaciteCarburant() const {
    return CapaciteCarburant;
}

float Vaisseau::getPrixDeLocation() const {
    return PrixDeLocation;
}

bool Vaisseau::operator==(const Vaisseau& vaisseauComparaison) const {
    if (NomModele == vaisseauComparaison.getNomModele() && CapaciteCarburant == vaisseauComparaison.getCapaciteCarburant()) {
        return true;
    }
    return false;
}

void Vaisseau::afficherInfos() const {
    std::cout << "Modèle : " << NomModele << "\nCapacite de carburant : " << CapaciteCarburant <<
        "\nPrix de location : " << PrixDeLocation << "\n";
    //pas sûr si c'est exactement ça. On a le choix ou c'est imposé ?
}