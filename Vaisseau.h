
#pragma once
#include <string>
#include <iostream> //si afficherInfos retourne un string au final, alors cette ligne est supprimée et iostream est include dans PlateauDeJeu.h.


class Vaisseau { // à voir si on fait pas une structure à la place d'une classe
    std::string NomModele;
    float CapaciteCarburant;
    float PrixDeLocation;
public:
    explicit Vaisseau(); //Vaisseau que l'on defini comme NULL, permet de gérer les cas particuliers. Déclaré explicit pour éviter que le constructeur soit utilisé involontairement quelque part dans le code.
    Vaisseau(const std::string& nm, float cc, float pdl = 0.0);
    ~Vaisseau() = default; // en fait je pense pas qu'il faudra modifier le destructeur de base
    const std::string& getNomModele() const;
    float getCapaciteCarburant() const;
    float getPrixDeLocation() const;
    bool operator==(const Vaisseau& vaisseauComparaison) const;
    void afficherInfos() const; //pourrait aussi etre un string qui est retourné
};