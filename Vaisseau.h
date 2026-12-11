
#pragma once
#include <string>
#include <iostream>


class Vaisseau {
    std::string NomModele;
    float CapaciteCarburant;
public:
    explicit Vaisseau(); //Vaisseau que l'on defini comme NULL, permet de gérer les cas particuliers. Déclaré explicit pour éviter que le constructeur soit utilisé involontairement quelque part dans le code.
    Vaisseau(const std::string& nm, float cc);
    ~Vaisseau() = default;
    const std::string& getNomModele() const;
    float getCapaciteCarburant() const;
    bool operator==(const Vaisseau& vaisseauComparaison) const;
    void afficherInfos() const;
};