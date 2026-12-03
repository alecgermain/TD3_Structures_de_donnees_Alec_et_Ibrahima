
#include "Planete.h"


Planete::Planete(const std::string& np, float x, float y, int p, const std::string& n, float pe) : NomPlanete(np),
    X(x), Y(y), Population(p), Nation(n), PrixEssenceParDistance(pe) {}

void Planete::afficherInfos() const {
    std::cout << "Planète : " << NomPlanete << "\nCoordonnées : " << X << ", " << Y << "\nPopulation : " << Population
    << "\nNation : " << Nation << "Prix de l'essence par unité de distance : " << PrixEssenceParDistance << "\n";
    //pas sûr si c'est exactement ça. On a le choix ou c'est imposé ?
}