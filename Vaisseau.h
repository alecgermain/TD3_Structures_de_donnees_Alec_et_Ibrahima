
#pragma once
#include <string>
#include <iostream> //si afficherInfos retourne un string au final, alors cette ligne est supprimée et iostream est include dans PlateauDeJeu.h.


class Vaisseau { // à voir si on fait pas une structure à la place d'une classe
    std::string NomModele;
    float CapaciteCarburant;
public:
    Vaisseau(const std::string& nm, float cc);
    ~Vaisseau() = default; // en fait je pense pas qu'il faudra modifier le destructeur de base
    const std::string& getNomModele() const;
    float getCapaciteCarburant() const;
    void afficherInfos() const; //pourrait aussi etre un string qui est retourné
};