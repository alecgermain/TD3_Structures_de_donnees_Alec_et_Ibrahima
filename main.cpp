
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "PlateauDeJeu.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Erreur : fichier de transactions manquant.\n";
        return 1;
    }

    std::ifstream fichier(argv[1], std::ios::in);

    if (!fichier)
    {
        std::cout << "Impossible de l'ouvrir\n";
        return 1;
    }

    std::cout << "Ouvert\n";

    PlateauDeJeu plateau;
    std::string ligne;
    std::string fichierSortie;

    while (std::getline(fichier, ligne))
    {
        std::cout << ligne << "\n";

        std::istringstream flux(ligne);
        std::string operation;
        std::string parametre;
        std::string source;
        std::string destination;

        flux >> operation;

        if (operation == "#P")
        {
            flux >> parametre;
            std::ifstream fichierPlanetes(parametre);
            const std::string& nomFichierPlanetes = parametre;

            if (!fichierPlanetes)
            {
                std::cout << "Impossible d'ouvrir " << parametre << "\n";
                return 1;
            }

            plateau.chargerPlanetes(fichierPlanetes, nomFichierPlanetes);
        }

        if (operation == "#V")
        {
            flux >> parametre;
            std::ifstream fichierVaisseaux(parametre);

            if (!fichierVaisseaux)
            {
                std::cout << "Impossible d'ouvrir " << parametre << "\n";
                return 1;
            }

            plateau.chargerVaisseaux(fichierVaisseaux);
        }

        if (operation == "?1")
        {
            flux >> parametre >> source >> destination;
            if (!plateau.existeChemin(parametre, source, destination))
                std::cout << "Aucun Chemin\n";
            else
                std::cout << "Chemin Trouvé\n";
        }

        if (operation == "?2")
        {
            fichierSortie.clear();
            flux >> parametre >> source >> destination >> fichierSortie;

            std::fstream sortie(fichierSortie, std::ios::out);

            if (!sortie)
                std::cout << "Erreur d'ouverture du fichier.\n";
            else
            {
                plateau.afficherCheminPlusCourt(parametre, source, destination, sortie);
            }
            sortie.close();
        }

        if (operation == "?3")
        {
            fichierSortie.clear();
            flux >> parametre >> source >> destination >> fichierSortie;

            std::fstream sortie(fichierSortie, std::ios::out);

            if (!sortie)
                std::cout << "Erreur d'ouverture du fichier.\n";
            else
            {
                plateau.afficherCheminMoinsDispendieux(parametre, source, destination, sortie);
            }
            sortie.close();
        }

        if (operation == "?4")
        {
            fichierSortie.clear();
            flux >> parametre >> source >> destination >> fichierSortie;

            std::fstream sortie(fichierSortie, std::ios::out);

            if (!sortie)
                std::cout << "Erreur d'ouverture du fichier.\n";
            else
            {
                plateau.afficherCheminMoinsDispendieuxLocation(parametre, source, destination, sortie);
            }
            sortie.close();
        }

        if (operation == "/")
        {
            std::string nation1;
            std::string nation2;

            flux >> nation1 >> nation2;
            plateau.appliquerConflit(nation1, nation2);
        }

        if (operation == "!S")
        {
            fichierSortie.clear();
            flux >> parametre >> fichierSortie;

            std::fstream sortie(fichierSortie, std::ios::out);

            if (!sortie)
                std::cout << "Erreur d'ouverture du fichier.\n";
            else
            {
                plateau.afficherSecteurs(parametre, sortie);
            }
            sortie.close();
        }

        if (operation == "&")
        {
            plateau.afficherPlanetesVaisseauxConflits();
        }
    }

    return 0;
}