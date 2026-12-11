#include <sstream>
#include "PlateauDeJeu.h"


/*
 * Utilisée pour créer des listes chainées lors des méthodes qui utilisent l'algorithme
 * de Dijkstra. C'est l'équivalent d'un noeud de liste chainée à la différence qu'il a un
 * seul constructeur et qu'au lieu d'avoir un pointeur vers suivant, on a l'élément précédent.
 */
template <typename Element>
struct Sommet {
    Element element;
    std::optional<Element> precedent;
    Sommet(const Element& infoElement)
        : element(infoElement), precedent(std::nullopt) {}
};

void PlateauDeJeu::ajouterVaisseau(const Vaisseau &nouveauVaisseau)
{
    vaisseaux.push_back(nouveauVaisseau);
}

void PlateauDeJeu::ajouterPlanete(const Planete &nouvellePlanete)
{
    planetes.push_back(nouvellePlanete);
    grapheDePlanetes.ajouterElement(nouvellePlanete);
}

const Vaisseau &PlateauDeJeu::trouverVaisseau(const std::string &vaisseauCherche) const
{
    for (const Vaisseau &vaisseau : vaisseaux)
    {
        if (vaisseau.getNomModele() == vaisseauCherche)
        {
            return vaisseau;
        }
    }
    return vaisseauNullPlateau; // Planete que nous avons definie comme NULL, sensé causer une erreur plus loin.
}

const Planete &PlateauDeJeu::trouverPlanete(const std::string &planeteCherchee) const
{
    for (const Planete &planete : planetes)
    {
        if (planete.getNomPlanete() == planeteCherchee)
        {
            return planete;
        }
    }
    return planeteNullPlateau; // Planete que nous avons definie comme NULL, sensé causer une erreur plus loin.
}

float PlateauDeJeu::calculerDistance(const Planete& planete1, const Planete& planete2) const {
    return std::sqrt((planete2.getX().value() - planete1.getX().value()) * (planete2.getX().value() - planete1.getX().value()) +
        (planete2.getY().value() - planete1.getY().value()) * (planete2.getY().value() - planete1.getY().value()));
}

float PlateauDeJeu::calculerCout(const Planete& planete1, const Planete& planete2) const {
    return calculerDistance(planete1, planete2) * planete1.getPrixEssenceParDistance();
}

void PlateauDeJeu::chargerPlanetes(std::ifstream &is, const std::string& nomFichier)
{
    std::string ligne;

    while (std::getline(is, ligne))
    {
        std::istringstream fluxLigne(ligne);
        std::string np;
        double x;
        double y;
        int p;
        std::string n;
        double pe;
        fluxLigne >> np >> x >> y >> p >> n >> pe;
        Planete nouvelleplanete(np, x, y, p, n, pe);
        this->ajouterPlanete(nouvelleplanete);
    }
    fichierPlanetesCharge = nomFichier;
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

bool PlateauDeJeu::existeChemin(const std::string &vaisseau, const std::string &planete1, const std::string &planete2)
{
    if (planete1 == planete2) {
        return true;
    }
    const Planete &planeteDepart = trouverPlanete(planete1);
    const Planete &planeteArrivee = trouverPlanete(planete2);
    Planete planeteNull = Planete();
    const Vaisseau &vaisseauTrajet = trouverVaisseau(vaisseau);
    Vaisseau vaisseauNull = Vaisseau();
    if (planeteDepart == planeteNull || planeteArrivee == planeteNull || vaisseauTrajet == vaisseauNull) { // voudrait dire que trouverPlanete a pas trouve de planete du bon nom ou que trouverVaisseau a pas trouve de vaisseau du bon nom.
        std::cout << "La ou les planete(s) ou le vaisseau n'existe pas dans le plateau de jeu.\n";
        return false;
    }
    grapheDePlanetes.enleverMarques();
    std::queue<Planete> file;
    file.push(planeteDepart);
    grapheDePlanetes.marquerElement(planeteDepart);

    while (!file.empty())
    {
        Planete planeteRetire = file.front();
        file.pop();
        if (planeteRetire == planeteArrivee) {
            return true;
        }
        for (std::optional<Arete<Planete>> areteCourante = grapheDePlanetes.premiereArete(planeteRetire);
            grapheDePlanetes.estArete(areteCourante);
            areteCourante = grapheDePlanetes.prochaineArete(areteCourante))
        {
            if (!(vaisseauTrajet.getCapaciteCarburant() < calculerDistance(planeteRetire, areteCourante.value().element2))) {
                if (!grapheDePlanetes.estMarque(areteCourante.value().element2))
                {
                    grapheDePlanetes.marquerElement(areteCourante.value().element2);
                    file.push(areteCourante.value().element2);
                }
            }
        }
    }

    return false;
}

void PlateauDeJeu::afficherCheminPlusCourt(const std::string &vaisseau, const std::string &planete1,
                                           const std::string &planete2, std::fstream &os) {
    const Planete &planeteDepart = trouverPlanete(planete1);
    const Planete &planeteArrivee = trouverPlanete(planete2);
    Planete planeteNull = Planete();
    const Vaisseau &vaisseauTrajet = trouverVaisseau(vaisseau);
    Vaisseau vaisseauNull = Vaisseau();
    if (planeteDepart == planeteNull || planeteArrivee == planeteNull || vaisseauTrajet == vaisseauNull) { // voudrait dire que trouverPlanete a pas trouve de planete du bon nom ou que trouverVaisseau a pas trouve de vaisseau du bon nom.
        std::cout << "Une des planetes ou alors le vaisseau n'existe pas dans le plateau de jeu.\n";
        return;
    }
    grapheDePlanetes.enleverMarques();
    std::vector<Planete> sommetsNonFixes = planetes;
    std::map<Planete, float> T;
    for (const Planete& planete : sommetsNonFixes)
    {
        T[planete] = std::numeric_limits<float>::max();
    }
    T[planeteDepart] = 0.0;
    float distanceMinimale = std::numeric_limits<float>::max();
    Planete planeteTraitee = planeteDepart;
    std::vector<Sommet<Planete>> sommetsOptimise; //Tous les sommets contiennent le sommet précédent par lequel on passe pour avoir le chemin le plus court vers le sommet de destination. Le sommet initial pointe vers lui-meme.
    for (const Planete& planete : planetes) {
        sommetsOptimise.emplace_back(planete); //emplace_back s'occupe de faire un push back en utilisant le constructeur par deplacement de NoeudListeChainee. Equivalent de push_back, mais pas besoin de specifier le type au complet.
    }

    while (!sommetsNonFixes.empty())
    {
        distanceMinimale = std::numeric_limits<float>::max();
        for (const Planete& planete : sommetsNonFixes)
        {
            if (T[planete] < distanceMinimale) {
                distanceMinimale = T[planete];
                planeteTraitee = planete;
            }
        }
        if (distanceMinimale == std::numeric_limits<float>::max()) {
            break;
        }

        for (int i = 0; i < sommetsNonFixes.size(); i++) {
            if (sommetsNonFixes[i] == planeteTraitee) {
                sommetsNonFixes.erase(sommetsNonFixes.begin() + i);
                break;
            }
        }

        for (ListeChainee<Planete> listePlanetes : grapheDePlanetes.getListesAdjacence()) {
            if (listePlanetes.tete->suivant->element == planeteTraitee) {
                listePlanetes.courant = listePlanetes.tete->suivant->suivant;
                while (listePlanetes.courant != nullptr) {
                    if (T[listePlanetes.courant->element] > T[planeteTraitee] +
                        calculerDistance(planeteTraitee, listePlanetes.courant->element) &&
                            vaisseauTrajet.getCapaciteCarburant() >=
                                calculerDistance(planeteTraitee, listePlanetes.courant->element)) {
                        T[listePlanetes.courant->element] = T[planeteTraitee] +
                            calculerDistance(planeteTraitee, listePlanetes.courant->element);
                        for (Sommet<Planete>& sommet : sommetsOptimise) {
                            if (sommet.element == listePlanetes.courant->element) {
                                sommet.precedent = planeteTraitee;
                                break;
                            }
                        }
                    }
                    listePlanetes.courant = listePlanetes.courant->suivant;
                }
            }
        }
    }

    ListeChainee<Planete> listeOptimisee;
    Planete planeteActuelle = planeteArrivee;
    bool cheminTrouve = false;
    for (int i = 0; i < sommetsOptimise.size(); i++) {
        listeOptimisee.ajouterElement(planeteActuelle);
        if (planeteActuelle == planeteDepart) {
            cheminTrouve = true;
            break;
        }
        bool predTrouve = false;
        for (const Sommet<Planete>& sommet : sommetsOptimise) {
            if (sommet.element == planeteActuelle && sommet.precedent.has_value()) {
                planeteActuelle = sommet.precedent.value();
                predTrouve = true;
                break;
            }
        }
        if (!predTrouve) {
            break;
        }
    }
    if (!cheminTrouve) {
        std::cout << "Aucun chemin accessible entre ces deux planetes.\n";
    }

    std::ostringstream osTemp1;
    osTemp1 << "ROUTE 2\n" << "PLANETES " << fichierPlanetesCharge << "\nVAISSEAU " << vaisseauTrajet.getNomModele() << " " <<
        vaisseauTrajet.getCapaciteCarburant() << "\n" << "DEPART " << planete1 << "\nARRIVEE " << planete2 << "\n";

    // Code de conflits de Ryso :
    std::istringstream fluxConflits(conflits);
    std::string nation1;
    std::string mot;
    std::string nation2;
    while (fluxConflits >> nation1 >> mot >> nation2)
    {
        osTemp1 << "CONFLIT " << nation1 << " " << nation2 << "\n";
    }

    // Code de conflits de Alec :
    // int positionPrecedente = 0;
    // int positionActuelle = 0;
    // std::string conflit;
    // while ((positionActuelle = conflits.find("\n",positionPrecedente) != std::string::npos)) { //std::string::npos est une constante qui donne false si l'on cherche une chaine de caractere invalide. Ici, en l'occurence, ca va retourner false si le find ne trouve pas de "\n". Demandé a l'ia pour cette ligne-la.
    //     conflit = conflits.substr(positionPrecedente, positionActuelle - positionPrecedente);
    //     positionPrecedente = positionActuelle + 1;
    //     osTemp1 << "CONFLIT " << conflit << "\n";
    // }

    std::ostringstream osTemp2;
    int nombrePlanetesDuChemin = 0;
    float distanceTotale = 0.0;
    float coutTotal = 0.0;
    listeOptimisee.courant = listeOptimisee.tete->suivant;
    Planete planetePrecedente = listeOptimisee.tete->suivant->element;
    while (listeOptimisee.courant != nullptr) {
        osTemp2 << listeOptimisee.courant->element.getNomPlanete() << " " <<
            calculerDistance(planetePrecedente, listeOptimisee.courant->element) << " " <<
                calculerCout(planetePrecedente, listeOptimisee.courant->element) << "\n";
        distanceTotale += calculerDistance(planetePrecedente, listeOptimisee.courant->element);
        coutTotal += calculerCout(planetePrecedente, listeOptimisee.courant->element);
        planetePrecedente = listeOptimisee.courant->element;
        nombrePlanetesDuChemin++;
        listeOptimisee.courant = listeOptimisee.courant->suivant;
    }
    osTemp1 << "CHEMIN " << nombrePlanetesDuChemin << "\n" << osTemp2.str() << "TOTAL " << distanceTotale << " " <<
        coutTotal << " " << nombrePlanetesDuChemin - 2 << "\n";
    os << osTemp1.str();
    std::cout << osTemp1.str();
}

void PlateauDeJeu::afficherCheminMoinsDispendieux(const std::string &vaisseau, const std::string &planete1,
                                                  const std::string &planete2, std::fstream &os) {

    const Planete &planeteDepart = trouverPlanete(planete1);
    const Planete &planeteArrivee = trouverPlanete(planete2);
    Planete planeteNull = Planete();
    const Vaisseau &vaisseauTrajet = trouverVaisseau(vaisseau);
    Vaisseau vaisseauNull = Vaisseau();
    if (planeteDepart == planeteNull || planeteArrivee == planeteNull || vaisseauTrajet == vaisseauNull) { // voudrait dire que trouverPlanete a pas trouve de planete du bon nom ou que trouverVaisseau a pas trouve de vaisseau du bon nom.
        std::cout << "Une des planetes ou alors le vaisseau n'existe pas dans le plateau de jeu.\n";
        return;
    }
    grapheDePlanetes.enleverMarques();
    std::vector<Planete> sommetsNonFixes = planetes;
    std::map<Planete, float> T;
    for (const Planete& planete : sommetsNonFixes)
    {
        T[planete] = std::numeric_limits<float>::max();
    }
    T[planeteDepart] = 0.0;
    float coutMinimal = std::numeric_limits<float>::max();
    Planete planeteTraitee = planeteDepart;
    std::vector<Sommet<Planete>> sommetsOptimise; //Tous les sommets contiennent le sommet précédent par lequel on passe pour avoir le chemin le plus court vers le sommet de destination. Le sommet initial pointe vers lui-meme.
    for (const Planete& planete : planetes) {
        sommetsOptimise.emplace_back(planete); //emplace_back s'occupe de faire un push back en utilisant le constructeur par deplacement de NoeudListeChainee. Equivalent de push_back, mais pas besoin de specifier le type au complet.
    }

    while (!sommetsNonFixes.empty())
    {
        coutMinimal = std::numeric_limits<float>::max();
        for (const Planete& planete : sommetsNonFixes)
        {
            if (T[planete] < coutMinimal) {
                coutMinimal = T[planete];
                planeteTraitee = planete;
            }
        }
        if (coutMinimal == std::numeric_limits<float>::max())
        {
            break;
        }
        for (int i = 0; i < sommetsNonFixes.size(); i++) {
            if (sommetsNonFixes[i] == planeteTraitee) {
                sommetsNonFixes.erase(sommetsNonFixes.begin() + i);
                break;
            }
        }
        for (ListeChainee<Planete> listePlanetes : grapheDePlanetes.getListesAdjacence()) {
            if (listePlanetes.tete->suivant->element == planeteTraitee) {
                listePlanetes.courant = listePlanetes.tete->suivant->suivant;
                while (listePlanetes.courant != nullptr) {
                    if (T[listePlanetes.courant->element] > T[planeteTraitee] +
                        calculerCout(planeteTraitee, listePlanetes.courant->element) &&
                            vaisseauTrajet.getCapaciteCarburant() >=
                                calculerDistance(planeteTraitee, listePlanetes.courant->element)) {
                        T[listePlanetes.courant->element] = T[planeteTraitee] +
                            calculerCout(planeteTraitee, listePlanetes.courant->element);
                        for (Sommet<Planete>& sommet : sommetsOptimise) {
                            if (sommet.element == listePlanetes.courant->element) {
                                sommet.precedent = planeteTraitee;
                                break;
                            }
                        }
                    }
                    listePlanetes.courant = listePlanetes.courant->suivant;
                }
            }
        }
    }
    ListeChainee<Planete> listeOptimisee;
    Planete planeteActuelle = planeteArrivee;
    bool cheminTrouve = false;
    for (int i = 0; i < sommetsOptimise.size(); i++) {
        listeOptimisee.ajouterElement(planeteActuelle);
        if (planeteActuelle == planeteDepart) {
            cheminTrouve = true;
            break;
        }
        bool predTrouve = false;
        for (const Sommet<Planete>& sommet : sommetsOptimise) {
            if (sommet.element == planeteActuelle && sommet.precedent.has_value()) {
                planeteActuelle = sommet.precedent.value();
                predTrouve = true;
                break;
            }
        }
        if (!predTrouve) {
            break;
        }
    }
    if (!cheminTrouve) {
        std::cout << "Aucun chemin accessible entre ces deux planetes.\n";
        // return;
    }

    std::ostringstream osTemp1;
    osTemp1 << "ROUTE 3\n" << "PLANETES " << fichierPlanetesCharge << "\nVAISSEAU " << vaisseauTrajet.getNomModele() << " " <<
        vaisseauTrajet.getCapaciteCarburant() << "\n" << "DEPART " << planete1 << "\nARRIVEE " << planete2 << "\n";

    // Code de conflits de Ryso :
    std::istringstream fluxConflits(conflits);
    std::string nation1;
    std::string mot;
    std::string nation2;
    while (fluxConflits >> nation1 >> mot >> nation2)
    {
        osTemp1 << "CONFLIT " << nation1 << " " << nation2 << "\n";
    }

    // Code de conflits de Alec :
    // int positionPrecedente = 0;
    // int positionActuelle = 0;
    // std::string conflit;
    // while ((positionActuelle = conflits.find("\n",positionPrecedente) != std::string::npos)) { //std::string::npos est une constante qui donne false si l'on cherche une chaine de caractere invalide. Ici, en l'occurence, ca va retourner false si le find ne trouve pas de "\n". Demandé a l'ia pour cette ligne-la.
    //     conflit = conflits.substr(positionPrecedente, positionActuelle - positionPrecedente);
    //     positionPrecedente = positionActuelle + 1;
    //     osTemp1 << "CONFLIT " << conflit << "\n";
    // }

    std::ostringstream osTemp2;
    int nombrePlanetesDuChemin = 0;
    float distanceTotale = 0.0;
    float coutTotal = 0.0;
    listeOptimisee.courant = listeOptimisee.tete->suivant;
    Planete planetePrecedente = listeOptimisee.tete->suivant->element;
    while (listeOptimisee.courant != nullptr) {
        osTemp2 << listeOptimisee.courant->element.getNomPlanete() << " " <<
            calculerDistance(planetePrecedente, listeOptimisee.courant->element) << " " <<
                calculerCout(planetePrecedente, listeOptimisee.courant->element) << "\n";
        distanceTotale += calculerDistance(planetePrecedente, listeOptimisee.courant->element);
        coutTotal += calculerCout(planetePrecedente, listeOptimisee.courant->element);
        planetePrecedente = listeOptimisee.courant->element;
        nombrePlanetesDuChemin++;
        listeOptimisee.courant = listeOptimisee.courant->suivant;
    }
    osTemp1 << "CHEMIN " << nombrePlanetesDuChemin << "\n" << osTemp2.str() << "TOTAL " << distanceTotale << " " <<
        coutTotal << " " << nombrePlanetesDuChemin - 2 << "\n";
    os << osTemp1.str();
    std::cout << osTemp1.str();
}

void PlateauDeJeu::appliquerConflit(const std::string &nation1, const std::string &nation2)
{
    if (nation1 == nation2)
    {
        std::cout << "Une nation ne peut pas etre en conflit avec elle-meme.\n";
        return;
    }
    Planete planete1 = Planete();
    Planete planete2 = Planete();
    Planete planeteNull = Planete();
    for (const Planete &planete : planetes)
    {
        if (planete.getNation() == nation1)
        {
            planete1 = planete;
        }
        if (planete.getNation() == nation2)
        {
            planete2 = planete;
        }
    }
    if (planete1 == planeteNull || planete2 == planeteNull)
    {
        std::cout << "Une des deux ou les deux nations ne sont pas des nations reeles habitantes sur une ou des planetes du plateau de jeu.";
        return;
    }
    grapheDePlanetes.nouveauConflit(planete1, planete2);
    conflits += nation1 + " " + nation2 + "\n";
}

void PlateauDeJeu::afficherSecteurs(const std::string &vaisseau, std::fstream &os)
{
    // Partie des composantes Connexes et tout... Faudra faire en sorte que la fonction soit faisable plusieurs fois, surement passer par graphe.h.
    const Vaisseau &vaisseauTrajet = trouverVaisseau(vaisseau);
    Vaisseau vaisseauNull = Vaisseau();
    if (vaisseauTrajet == vaisseauNull)
    { // voudrait dire que trouverPlanete a pas trouve de planete du bon nom ou que trouverVaisseau a pas trouve de vaisseau du bon nom.
        std::cout << "Vaisseau inexistant sur le plateau de jeu.\n";
        return;
    }
    grapheDePlanetes.enleverMarques();
    std::vector<Graphe<Planete>> secteurs; //chaque secteur est un sous-graphe, c'est a dire un graphe qui est une sous-partie du gros graphe
    std::queue<Planete> file; //file d'element ou de pointeur vers des elements ? a determiner
    //const Planete& planeteDepart = planetes[0]; //Ce n'est pas forcement important par quelle planete on commence, on va commencer par la premiere du vecteur planetes.
    std::ostringstream osTemp1;
    std::ostringstream osTemp2;
    int nombreSecteurs = 0;
    for (int i = 0; i < planetes.size(); i++) {
        const Planete& planeteTraitee = planetes[i];
        if (!grapheDePlanetes.estMarque(planeteTraitee)) {
            Graphe<Planete> grapheDuSecteur;
            nombreSecteurs++;
            file.push(planeteTraitee);
            grapheDePlanetes.marquerElement(planeteTraitee);
            while (!file.empty()) {
                Planete planeteDepart = file.front(); //pas sur du const et du &
                file.pop();
                // debut action(s) de previsite
                //verifier si file.front() a un conflit existant avec une planete qui est deja dans le secteur. Si oui, grapheDuSecteur.nouveauConflit()...
                int positionPrecedente = 0;
                int positionActuelle = 0;
                // while ((positionActuelle = conflits.find(planeteDepart.getNation(), positionPrecedente)) != std::string::npos) {
                std::istringstream fluxConflits(conflits);
                std::string nation1;
                std::string mot;
                std::string nation2;
                while (fluxConflits >> nation1 >> mot >> nation2)
                {
                    if (nation1 == planeteDepart.getNation()) {
                        for (int j = 0; j < grapheDuSecteur.getListesAdjacence().size(); j++) // for (const Planete& planeteDuSecteur : grapheDuSecteur.getListesAdjacence())
                            if (grapheDuSecteur.getListesAdjacence()[j].tete->suivant->element.getNation() == nation2) {
                                grapheDuSecteur.nouveauConflit(planeteDepart,
                                    grapheDuSecteur.getListesAdjacence()[j].tete->suivant->element);
                            }
                    }
                    if (nation2 == planeteTraitee.getNation()) {
                        for (int j = 0; j < grapheDuSecteur.getListesAdjacence().size(); j++) // for (const Planete& planeteDuSecteur : grapheDuSecteur.getListesAdjacence())
                            if (grapheDuSecteur.getListesAdjacence()[j].tete->suivant->element.getNation() == nation1) {
                                grapheDuSecteur.nouveauConflit(planeteDepart,
                                    grapheDuSecteur.getListesAdjacence()[j].tete->suivant->element);
                            }
                    }
                }
                    // for (int j = 0; j < grapheDuSecteur.getListesAdjacence().size(); j++) // for (const Planete& planeteDuSecteur : grapheDuSecteur.getListesAdjacence())
                    //     if (grapheDuSecteur.getListesAdjacence()[j].tete->suivant->element.getNation() == planeteDepart)
                grapheDuSecteur.ajouterElement(planeteDepart);
                // fin action(s) de previsite
                for (std::optional<Arete<Planete>> areteCourante = grapheDePlanetes.premiereArete(planeteDepart);
                    grapheDePlanetes.estArete(areteCourante); areteCourante = grapheDePlanetes.prochaineArete(areteCourante)) {
                        if (!grapheDePlanetes.estMarque(areteCourante.value().element2) && vaisseauTrajet.getCapaciteCarburant() >=
                                calculerDistance(areteCourante.value().element1, areteCourante.value().element2)) {
                            grapheDePlanetes.marquerElement(areteCourante.value().element2);
                            file.push(areteCourante.value().element2);
                        }
                    }
                // debut action(s) de postvisite

                //fin action(s) de postvisite
            }
            //afficher avec un std::cout et faire l'ecriture dans le fichier si il y a un fichier
            osTemp1 << "SECTEUR " << grapheDuSecteur.compterElements() << " ";
            for (int j = 0; j < grapheDuSecteur.compterElements(); j++) {
                osTemp1 << grapheDuSecteur.getListesAdjacence()[j].tete->suivant->element.getNomPlanete() << " ";
            }
            osTemp1 << "\n";
        }
    }
    osTemp2 << "SECTEURS " << nombreSecteurs << "\nPLANETES " << fichierPlanetesCharge << "\nVAISSEAU " <<
        vaisseauTrajet.getNomModele() << " " << vaisseauTrajet.getCapaciteCarburant() << "\n";

    // Code de conflits de Ryso :
    // std::istringstream fluxConflits(conflits);
    // std::string nation1;
    // std::string mot;
    // std::string nation2;
    // while (fluxConflits >> nation1 >> mot >> nation2)
    // {
    //     osTemp2 << "CONFLIT " << nation1 << " " << nation2 << "\n";
    // }

    // Code de conflits de Alec :
    int positionPrecedente = 0;
    int positionActuelle;
    std::string conflit;
    while ((positionActuelle = conflits.find("\n",positionPrecedente) != std::string::npos)) { //std::string::npos est une constante qui donne false si l'on cherche une chaine de caractere invalide. Ici, en l'occurence, ca va retourner false si le find ne trouve pas de "\n". Demandé a l'ia pour cette ligne-la.
        conflit = conflits.substr(positionPrecedente, positionActuelle - positionPrecedente);
        positionPrecedente = positionActuelle + 1;
        osTemp2 << "CONFLIT " << conflit << "\n";
    }

    os << osTemp2.str() << osTemp1.str(); //affiche dans le fichier
    std::cout << osTemp2.str() << osTemp1.str(); //affiche dans la console

    // J'IMAGINE QU'IL FAUT FAIRE QQCHOSE POUR QUE CA AFFICHE AVEC carte.py

// POUR ?2 ET ?3 : os << "PLANETES " << /*nom du fichier chargé de base + \n <<*/ "VAISSEAU " << vaisseauTrajet.getNomModele() << " " << vaisseauTrajet.getCapaciteCarburant() << "\nDEPART " << ;
// AUSSI VA FALLOIR MODIFIER LA METHODE DES NATIONS PCQ JE VIENS DE REALISER QU'UNE NATION PEUT ETRE SUR PLUSIEURS PLANETES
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