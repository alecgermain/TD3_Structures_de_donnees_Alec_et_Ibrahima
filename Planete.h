
#pragma once
#include <string>
#include <iostream> //si afficherInfos retourne un string au final, alors cette ligne est supprimée et iostream est include dans PlateauDeJeu.h.
#include <optional>


class Planete {
    std::string NomPlanete;
    std::optional<float> X; //Mettre dans le README : aide de l'IA pour trouver optional (Je savais qu'une fonction permettant d'avoir une valeur nulle au lieu de juste utiliser 0 qui serait moins sense dans ce contexte, mais j'ai eu besoin de demander a l'IA pour avoir le nom de cette fonction de la librairie standard, ainsi que des precisions sur son fonctionnement)
    std::optional<float> Y; //Mettre dans le README : aide de l'IA pour trouver optional (Je savais qu'une fonction permettant d'avoir une valeur nulle au lieu de juste utiliser 0 qui serait moins sense dans ce contexte, mais j'ai eu besoin de demander a l'IA pour avoir le nom de cette fonction de la librairie standard, ainsi que des precisions sur son fonctionnement)
    int Population; //Pour Population, pas besoin d'utiliser std::optional car c'est plus logique d'utiliser la valeur nulle de base (0) dans ce contexte.
    std::string Nation;
    float PrixEssenceParDistance; //Pour PrixEssenceParDistance, pas besoin d'utiliser std::optional car c'est plus logique d'utiliser la valeur nulle de base (0,0) dans ce contexte.
public:
    explicit Planete(); //Planete que l'on defini comme NULL, permet de gérer les cas particuliers. Déclaré explicit pour éviter que le constructeur soit utilisé involontairement quelque part dans le code.
    Planete(const std::string& np, float x, float y, int p, const std::string& n, float pe);
    ~Planete() = default; // en fait je pense pas qu'il faudra modifier le destructeur de base
    const std::string& getNomPlanete() const;
    const std::optional<float>& getX() const;
    const std::optional<float>& getY() const;
    const std::string& getNation() const;
    float getPrixEssenceParDistance() const;
    bool operator==(const Planete& planeteComparaison) const;
    bool operator<(const Planete& planeteComparaison) const; //Pour utilisation de std::map (ordre alphabetique des noms de planete)
    void afficherInfos() const; //pourrait aussi etre un string qui est retourné
};