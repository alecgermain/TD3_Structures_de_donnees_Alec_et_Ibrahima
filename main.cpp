
#pragma once
#include "PlateauDeJeu.h" //à revérifier


int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Erreur : fichier de transactions manquant.\n";
        return 1;
    }

    std::ifstream fichier;
    fichier.open(argv[1], std::ios::in);
    if (!fichier)
    {
        std::cout << "Impossible de l'ouvrir\n";
    }
  
    else
    {
        std::cou t << "Ouvert\n";
    }
}