
#pragma once
#include "Planete.h"
#include "Vaisseau.h"
#include "Graphe.h"
#include <fstream>
#include <map>
#include <algorithm>

class PlateauDeJeu {
    std::vector<Vaisseau> vaisseaux;
    std::vector<Planete> planetes;
    std::string conflits;
    Graphe<Planete> grapheDePlanetes;
    std::string fichierPlanetesCharge;
    Vaisseau vaisseauNullPlateau = Vaisseau();
    Planete planeteNullPlateau = Planete();
    void ajouterVaisseau(const Vaisseau& nouveauVaisseau);
    void ajouterPlanete(const Planete& nouvellePlanete);
    const Vaisseau& trouverVaisseau(const std::string& vaisseauCherche) const;
    const Planete& trouverPlanete(const std::string& planeteCherchee) const;
    float calculerDistance(const Planete& planete1, const Planete& planete2) const;
    float calculerCout(const Planete& planete1, const Planete& planete2) const;
public:
    PlateauDeJeu() = default;
    ~PlateauDeJeu() = default;
    void chargerPlanetes(std::ifstream& is, const std::string& nomFichier);
    void chargerVaisseaux(std::ifstream& is);
    bool existeChemin(const std::string& vaisseau, const std::string& planete1, const std::string& planete2);
    void afficherCheminPlusCourt(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void afficherCheminMoinsDispendieux(const std::string& vaisseau, const std::string& planete1,
        const std::string& planete2, std::fstream& os);
    void afficherCheminMoinsDispendieuxLocation(const std::string& planete1, const std::string& planete2, std::fstream& os);
    void appliquerConflit(const std::string& nation1, const std::string& nation2);
    void afficherSecteurs(const std::string& vaisseau, std::fstream& os);
    void afficherPlanetesVaisseauxConflits() const;
};