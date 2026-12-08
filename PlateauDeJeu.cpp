#include <sstream>
#include "PlateauDeJeu.h"

PlateauDeJeu::~PlateauDeJeu() {} // en fait il est default ?

void PlateauDeJeu::ajouterVaisseau(const Vaisseau &nouveauVaisseau)
{
    vaisseaux.push_back(nouveauVaisseau);
}

void PlateauDeJeu::ajouterPlanete(const Planete &nouvellePlanete)
{
    planetes.push_back(nouvellePlanete);
    grapheDePlanetes.ajouterElement(nouvellePlanete);
}

const Planete& PlateauDeJeu::trouverPlanete(const Planete& planeteCherchee) const {
    for (const Planete& planete : planetes) {
        if (planete == planeteCherchee) {
            return planete;
        }
    }
    return Planete(); //Planete que nous avons definie comme NULL, sensé causer une erreur plus loin.
}

void PlateauDeJeu::chargerPlanetes(std::ifstream &is)
{
    std::string ligne;

    while (std::getline(is, ligne))
    {
        std::istringstream fluxLigne(ligne);
        std::string np;
        double x;
        double y;
        int p; /*Pour les noms suis pas sur cest a voir */
        std::string n;
        double pe;

        fluxLigne >> np >> x >> y >> p >> n >> pe;

        Planete nouvelleplanete(np, x, y, p, n, pe);
        this->ajouterPlanete(nouvelleplanete);
    }
}

void PlateauDeJeu::chargerVaisseaux(std::ifstream &is)
{
    std::string ligne;

    while (std::getline(is, ligne))
    {
        std::istringstream fluxLigne(ligne);
        std::string nomModele;
        float capaciteCarburant;
        fluxLigne >> nomModele >> capaciteCarburant;
        Vaisseau nouveauVaisseau(nomModele, capaciteCarburant);
        this->ajouterVaisseau(nouveauVaisseau);
    }
}

// j'ai l'impression que pour cette méthode là on pourrait ne pas passer par PlateauDeJeu et donc passer du main à graphe directement.
bool PlateauDeJeu::existeChemin(const std::string &vaisseau, const std::string &planete1, const std::string &planete2)
{
    const Planete& planeteDepart = trouverPlanete(planete1);
    const Planete& planeteArrivee = trouverPlanete(planete2);
    grapheDePlanetes.enleverMarques();
    std::queue<Planete> file; //file d'element ou de pointeur vers des elements ? a determiner
    file.push(planete1);
    marquerElement(element1);
    while (!file.empty()) {
        Element& elementRetire = file.pop(); //pas sur du &
        if (elementRetire == element2 && carburantVaisseau > (std::sqrt())) { //action(s) de prévisite
            return true;
        }
        if
        for (Arete<Element>& areteCourante = premiereArete(elementRetire); estArete(areteCourante);
            areteCourante = prochaineArete(areteCourante)) {
            if (!estMarque(areteCourante.element2)) {
                marquerElement(areteCourante.element2); //tous les /*...*/ sont le mm element
                file.push(areteCourante.element2);
            }
            }
        //action(s) de postvisite
    }
    return false;
}

void PlateauDeJeu::afficherCheminPlusCourt(const std::string &vaisseau, const std::string &planete1,
                                           const std::string &planete2, std::fstream &os) const
{
}

void PlateauDeJeu::afficherCheminMoinsDispendieux(const std::string &vaisseau, const std::string &planete1,
                                                  const std::string &planete2, std::fstream &os) const
{
}

void PlateauDeJeu::appliquerConflit(const std::string &nation1, const std::string &nation2)
{
    // verifier si les nations sont bien correspondantes a des planetes du jeu
    // partie des changements dans le graphe...
    conflits += nation1 + " et " + nation2 + "\n";
}

void PlateauDeJeu::afficherSecteurs(const std::string &vaisseau, std::fstream &os) const
{
}

void PlateauDeJeu::afficherPlanetesVaisseauxConflits() const
{
    std::cout << "Planètes : \n";
    for (const Planete &planete : planetes)
    {
        planete.afficherInfos();
    }
    std::cout << "Vaisseaux : \n";
    for (const Vaisseau &vaisseau : vaisseaux)
    {
        vaisseau.afficherInfos();
    }
    std::cout << "Conflits : \n"
              << conflits;
}