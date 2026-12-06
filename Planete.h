
#pragma once
#include <string>
#include <iostream> //si afficherInfos retourne un string au final, alors cette ligne est supprimée et iostream est include dans PlateauDeJeu.h.


class Planete {
    std::string NomPlanete;
    float X;
    float Y;
    int Population;
    std::string Nation;
    float PrixEssenceParDistance;
public:
    Planete(const std::string& np, float x, float y, int p, const std::string& n, float pe);
    ~Planete() = default; // en fait je pense pas qu'il faudra modifier le destructeur de base
    const std::string& getNomPlanete() const;
    float getX() const;
    float getY() const;
    bool operator==(const Planete& planeteComparaison) const;
    void afficherInfos() const; //pourrait aussi etre un string qui est retourné
};