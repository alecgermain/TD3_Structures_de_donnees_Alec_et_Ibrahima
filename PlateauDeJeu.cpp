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

const Vaisseau& PlateauDeJeu::trouverVaisseau(const std::string& vaisseauCherche) const {
    for (const Vaisseau& vaisseau : vaisseaux) {
        if (vaisseau.getNomModele() == vaisseauCherche) {
            return vaisseau;
        }
    }
    return Vaisseau(); //Planete que nous avons definie comme NULL, sensé causer une erreur plus loin.
}

const Planete& PlateauDeJeu::trouverPlanete(const std::string& planeteCherchee) const {
    for (const Planete& planete : planetes) {
        if (planete.getNomPlanete() == planeteCherchee) {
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
    Planete planeteNull = Planete();
    const Vaisseau& vaisseauTrajet = trouverVaisseau(vaisseau);
    Vaisseau vaisseauNull = Vaisseau();
    if (planeteDepart == planeteNull || planeteArrivee == planeteNull || vaisseauTrajet == vaisseauNull) { //voudrait dire que trouverPlanete a pas trouve de planete du bon nom ou que trouverVaisseau a pas trouve de vaisseau du bon nom.
        return false;
    }
    grapheDePlanetes.enleverMarques();
    std::queue<Planete> file; //file d'element ou de pointeur vers des elements ? a determiner
    file.push(planeteDepart);
    grapheDePlanetes.marquerElement(planeteDepart);
    while (!file.empty()) {
        Planete& planeteRetire = file.front(); //pas sur du &
        file.pop();
        if (planeteRetire == planeteArrivee && vaisseauTrajet.getCapaciteCarburant() >
            std::sqrt(planeteRetire.getX().value() * planeteRetire.getX().value() +
                planeteArrivee.getY().value() * planeteRetire.getY().value())) { //action(s) de prévisite
            return true;
        } //STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY STAND BY
        if
        for (Arete<Planete>& areteCourante = grapheDePlanetes.premiereArete(planeteRetire); grapheDePlanetes.estArete(areteCourante);
            areteCourante = grapheDePlanetes.prochaineArete(areteCourante)) {
            if (!grapheDePlanetes.estMarque(areteCourante.element2)) {
                grapheDePlanetes.marquerElement(areteCourante.element2); //tous les /*...*/ sont le mm element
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
    int T[planetes.size()];
    for (con)
        std::numeric_limits<float>::max()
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

void PlateauDeJeu::afficherSecteurs(const std::string &vaisseau, std::fstream &os)
{
    //Partie des composantes Connexes et tout... Faudra faire en sorte que la fonction soit faisable plusieurs fois, surement passer par graphe.h.
    const Vaisseau& vaisseauTrajet = trouverVaisseau(vaisseau);
    Vaisseau vaisseauNull = Vaisseau();
    if (vaisseauTrajet == vaisseauNull) { //voudrait dire que trouverPlanete a pas trouve de planete du bon nom ou que trouverVaisseau a pas trouve de vaisseau du bon nom.
        std::cout << "Vaisseau inexistant sur le plateau de jeu.\n";
    }
    grapheDePlanetes.enleverMarques();
    std::queue<Planete> file; //file d'element ou de pointeur vers des elements ? a determiner
    const Planete& planeteDepart = planetes[0]; //Ce n'est pas forcement important par quelle planete on commence, on va commencer par la premiere du vecteur planetes.
    file.push(planeteDepart);
    grapheDePlanetes.marquerElement(planeteDepart);
    while (!file.empty()) {
        Planete& planeteRetire = file.front(); //pas sur du &
        file.pop();
        //action(s) de previsite
        for (Arete<Planete> areteCourante = grapheDePlanetes.premiereArete(planeteRetire); grapheDePlanetes.estArete(areteCourante);
            areteCourante = grapheDePlanetes.prochaineArete(areteCourante)) {
            if (!grapheDePlanetes.estMarque(areteCourante.element2)) {
                grapheDePlanetes.marquerElement(areteCourante.element2); //tous les /*...*/ sont le mm element
                file.push(areteCourante.element2);
            }
            }
        //action(s) de postvisite
    }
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