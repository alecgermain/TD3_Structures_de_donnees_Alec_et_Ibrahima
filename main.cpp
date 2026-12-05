#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "PlateauDeJeu.h" //à revérifier

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Erreur : fichier de transactions manquant.\n";
        return 1;
    }

    std::ifstream fichier;
    fichier.open(argv[1], std::ios::in);
    if (!fichier)
    {
        std::cout << "Impossible de l'ouvrir\n";
        return 1;
    }

    else
    {
        std::cout << "Ouvert\n";
    }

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
        flux >> operation >> parametre >> source >> destination;

        if (operation == "?1")
        {
            if (!plateau.existeChemin(parametre, source, destination))
            {
                std::cout << "Aucun Chemin " << "\n";
            }

            else
            {
                std::cout << "Chemin Trouvé" << "\n";
            }
        }

        else if (operation == "#P")
        {
            std::ifstream fichierPlanetes(parametre);

            if (!fichierPlanetes)
            {
                std::cout << "Impossible d'ouvrir " << parametre << "\n";
                return 1;
            }

            else
            {
                plateau.chargerPlanetes(fichierPlanetes);
            }
        }

        else if (operation == "#V")
        {
            std::ifstream fichierVaisseaux(parametre);

            if (!fichierVaisseaux)
            {
                std::cout << "Impossible d'ouvrir " << parametre << "\n";
                return 1;
            }

            else
            {
                plateau.chargerVaisseaux(fichierVaisseaux);
            }
        }
        if (operation == "?2")
        {
            flux >> fichierSortie;
            if (!fichierSortie.empty())
            {
                std::fstream sortie(fichierSortie, std::ios::out);
                if (!sortie)
                {
                    std::cout << "Erreur : impossible de créer le fichier de sortie.\n";
                }

                else
                {
                    plateau.afficherCheminPlusCourt(parametre, source, destination, sortie);
                }
            }
        }

        else if (operation == "?3")
        {
            flux >> fichierSortie;
            if (!fichierSortie.empty())
            {
                std::fstream sortie(fichierSortie, std::ios::out);

                if (!sortie)
                {
                    std::cout << "Erreur d'ouverture du fichier.\n";
                }
                else
                {
                   plateau.afficherCheminMoinsDispendieux(parametre, source, destination, sortie);
                }
            }

        }

        if (operation == "/")
        {
            std::string nation1;
            std::string nation2;
            flux >> nation1 >> nation2 ;
            plateau.appliquerConflit ( nation1 , nation2);
        }

        else if (operation == "!S")
        {
            flux >> fichierSortie;
            if (!fichierSortie.empty())
            {
                  std::fstream sortie(fichierSortie, std::ios::out);

                if (!sortie)
                {
                    std::cout << "Erreur d'ouverture du fichier.\n";
                }
                else
                {
                   plateau.afficherSecteurs(parametre , sortie);
                }
            }
            
        }
        
        
    }
