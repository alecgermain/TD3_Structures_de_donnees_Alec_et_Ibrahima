
#include "Planete.h"


Planete::Planete() : NomPlanete(""), X(std::nullopt), Y(std::nullopt), Population(0), Nation(""), PrixEssenceParDistance(0.0) {}

Planete::Planete(const std::string& np, float x, float y, int p, const std::string& n, float pe) : NomPlanete(np),
    X(x), Y(y), Population(p), Nation(n), PrixEssenceParDistance(pe) {}

const std::string& Planete::getNomPlanete() const {
    return NomPlanete;
}

const std::optional<float>& Planete::getX() const {
    return X;
}

const std::optional<float>& Planete::getY() const {
    return Y;
}

const std::string& Planete::getNation() const {
    return Nation;
}

float Planete::getPrixEssenceParDistance() const {
    return PrixEssenceParDistance;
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

bool Planete::operator<(const Planete& planeteComparaison) const {
    return NomPlanete < planeteComparaison.NomPlanete;
}

void Planete::afficherInfos() const {
    std::cout << "Planète : " << NomPlanete << "\nCoordonnées : " << X.value() << " ; " << Y.value() << "\nPopulation : " << Population
    << "\nNation : " << Nation << "\nPrix de l'essence par unité de distance : " << PrixEssenceParDistance << "\n";
    //pas sûr si c'est exactement ça. On a le choix ou c'est imposé ?
}