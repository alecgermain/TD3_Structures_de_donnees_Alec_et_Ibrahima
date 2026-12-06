
#include "Planete.h"


Planete::Planete(const std::string& np, float x, float y, int p, const std::string& n, float pe) : NomPlanete(np),
    X(x), Y(y), Population(p), Nation(n), PrixEssenceParDistance(pe) {}

const std::string& Planete::getNomPlanete() const {
    return NomPlanete;
}

float Planete::getX() const {
    return X;
}

float Planete::getY() const {
    return Y;
}

/*
 * Nous jugeons logiquement que si l'on parle de deux planetes dont le
 * nom et les coordonnees sont les memes, il s'agit de la meme planete.
 */
bool Planete::operator==(const Planete& planeteComparaison) const {
    if (NomPlanete == planeteComparaison.getNomPlanete() && X == planeteComparaison.getX() && Y == planeteComparaison.getY()) {
        return true;
    }
    return false;
}

void Planete::afficherInfos() const {
    std::cout << "Planète : " << NomPlanete << "\nCoordonnées : " << X << ", " << Y << "\nPopulation : " << Population
    << "\nNation : " << Nation << "Prix de l'essence par unité de distance : " << PrixEssenceParDistance << "\n";
    //pas sûr si c'est exactement ça. On a le choix ou c'est imposé ?
}