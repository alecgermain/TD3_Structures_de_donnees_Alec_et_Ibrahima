
#pragma once
#include <vector>
#include <queue>
#include <cmath>
#include <optional>


template <typename Element> //dans le contexte de notre travail, les elements vont toujours etre des planetes je crois
struct NoeudListeChainee {
    Element element; //faut créer explicitement element (avec le constructeur)
    NoeudListeChainee *suivant;
    //on aura surement besoin de juste un des deux constructeurs mais pour l'instant je mets les deux.
    NoeudListeChainee(const Element &infoElement, NoeudListeChainee *noeudSuivant = nullptr) : element(infoElement),
        suivant(noeudSuivant) {}
    NoeudListeChainee(NoeudListeChainee *noeudSuivant = nullptr) : suivant(noeudSuivant) {}
    NoeudListeChainee(const NoeudListeChainee& noeudCopy) = delete; //Eviter la copie des noeuds evite beaucoup de problemes potentiels.
    //NoeudListeChainee(const NoeudListeChainee&& noeudDeplacement) : element(std::move(noeudDeplacement.element)) {} //faire qqchose pour suivant ? // Cependant pertinent d'implementer un constructeur par deplacement pour pouvoir quand meme stocker des noeuds dans un vecteur avec push_back (push_back doit forcement utiliser un constructeur par copie ou un constructeur par deplacement)
    //Pas besoin de destructeur ?
};

template <typename Element> //le template est utilisé de la même manière que dans la structure des noeuds, pour garder l'aspect générique de la structure.
struct ListeChainee {
    NoeudListeChainee<Element>* tete;
    NoeudListeChainee<Element>* queue;
    NoeudListeChainee<Element>* courant;
    ListeChainee() {
        tete = queue = courant = new NoeudListeChainee<Element>();
    }
    ListeChainee(const ListeChainee& listeChaineeCopy) { //implementation du contructeur copie evite que deux listes issues d'une copie gerent exactement les memes pointeurs (on veut des pointeurs differents mais qui pointent vers les memes valeurs). PS: on utilise vrm la copie de Liste en fait ? Jpense que dasn tous les cas on laisse le constructeur copie pareil mais peut etre preciser qu'on l'utilise pas justement.
        tete = queue = courant = new NoeudListeChainee<Element>();
        NoeudListeChainee<Element>* temp = listeChaineeCopy.tete->suivant;
        while (temp != nullptr) {
            ajouterElement(temp->element);
            temp = temp->suivant;
        }
    }
    ~ListeChainee() {
        while (tete != nullptr) {
            courant = tete;
            tete = tete->suivant;
            delete courant;
        }
    }
    ListeChainee& operator=(const ListeChainee&) = delete;
    void ajouterElement(const Element& nouvelElement) {
        queue = queue->suivant = new NoeudListeChainee<Element>(nouvelElement);
    }
    void supprimerElement(const Element& elementASupprimer) {
        NoeudListeChainee<Element>* precedent = tete;
        while (precedent->suivant != nullptr) {
            if (precedent->suivant->element == elementASupprimer) {
                NoeudListeChainee<Element>* aSupprimer = precedent->suivant;
                precedent->suivant = aSupprimer->suivant;
                if (aSupprimer == queue) queue = precedent;
                delete aSupprimer;
            } else {
                precedent = precedent->suivant;
            }
        }
        courant = tete;
        // courant = tete;
        // while (courant->suivant != queue) {
        //     if (courant->suivant->element == elementASupprimer) {
        //         NoeudListeChainee<Element>* ptrTemp = courant->suivant;
        //         courant->suivant = courant->suivant->suivant;
        //         delete ptrTemp;
        //     }
        //     courant = courant->suivant;
        // }
        // if (/*courant->suivant == queue && */courant->suivant->element == elementASupprimer) {
        //     // NoeudListeChainee<Element> temp =
        //     queue = courant;
        //     delete courant->suivant;
        // }
    }
    //besoin d'autre chose ?
};

template <typename Element>
struct Arete {
    Element element1;  // NoeudListeChainee<Element> noeudElement1;
    Element element2;  // NoeudListeChainee<Element> noeudElement2;
    Arete() : element1(), element2() {}
    Arete(const Element& premierElement, const Element& deuxiemeElement) :  // Arete(const NoeudListeChainee<Element>& premierNoeudElement, const NoeudListeChainee<Element>& deuxiemeNoeudElement) :
        element1(premierElement), element2(deuxiemeElement) {}  //      noeudElement1(premierNoeudElement), noeudElement2(deuxiemeNoeudElement) {}
    //Est-ce qu'il faut traiter le fait qu'une arete peut etre dans les deux sens et rester la mm arete (element 1 -> element2 est la mm chose que element2 -> element1) et si oui est-ce qu'il faut le faire ici
};

template <typename Element>
struct Sommet {
    Element element; //faut créer explicitement element (avec le constructeur)
    Sommet *suivant;
    //on aura surement besoin de juste un des deux constructeurs mais pour l'instant je mets les deux.
    Sommet(const Planete &infoElement, Sommet *noeudSuivant = nullptr) : element(infoElement),
        suivant(noeudSuivant) {}
    Sommet(Sommet *noeudSuivant = nullptr) : suivant(noeudSuivant) {}
    Sommet(const Sommet& noeudCopy) = delete; //Eviter la copie des noeuds evite beaucoup de problemes potentiels.
    Sommet(const Sommet&& noeudDeplacement) : element(std::move(noeudDeplacement.element)),
        suivant(std::move(noeudDeplacement.suivant)) {} //faire qqchose pour suivant ? // Cependant pertinent d'implementer un constructeur par deplacement pour pouvoir quand meme stocker des noeuds dans un vecteur avec push_back (push_back doit forcement utiliser un constructeur par copie ou un constructeur par deplacement)
    //Pas besoin de destructeur ?
};

//A mettre dans le README : choix de parcours en profondeur (DFS), car utilisation d'un vecteur pour regrouper les elements marques et dans l'utilisation d'un vecteur, la suppression ou l'ajout a la fin est de complexite constante, alors que l'ajout ou la suppression au debut est de complexite O(n). Evidemment, la recherche en profondeur utilise une pile (Last in first out) alors que la recherche en largeur aurait impliquee l'utilisation d'une file (First in first out). L'utilisation d'une pile permet de remplir le vecteur en O(1) et le vider en O(n), alors que l'utilisation d'une file nous permettrait quand meme de le remplir en O(1), mais de le vider en O(n^2). (A revoir)
//en fait je crois que liste d'adjacence = plus facile de faire recherche en longueur et matrice d'adjacence = bien pour faire recherche en largeur, alors j'ai l'impression que c mieux de tenter recherche en largeur legit. Aussi en relisant g l'impression que c'est de la bullshit ce que j'ai ecrit en haut. ca a pas rapport nan ?
template <typename Element>
class Graphe { //a la toute fin, verifier quelle methodes devrait etre publiques et lesquelles devraient etre privees et modifier convenablement
    std::vector<ListeChainee<Element>> ListesAdjacence;
    std::vector<Element> ElementsMarques; //voir si on l'utilise, irait avec marquerElement et enlevermarques si c'est le cas. En vrai jpense que juste on va trouver un moyen de marquer localement à chaque méthode.
public:
    Graphe() = default;
    ~Graphe() = default;
    // {
        // for (int i = 0; i < ElementsMarques.size(); i++) {
        //     delete ElementsMarques[i];
        // }
        //Normalement la destruction de ListesAdjacence se fait tres bien toute seule en appelant pour chaque element du vecteur le ~ListeChainee() que j'ai implemente.
    // }
    const std::vector<ListeChainee<Element>>& getListesAdjacence() {
        return ListesAdjacence;
    }
    void ajouterElement(const Element& nouvelElement) {
        ListeChainee<Element> nouvelleListeAdjacence = ListeChainee<Element>();
        nouvelleListeAdjacence.ajouterElement(nouvelElement);
        for (ListeChainee<Element>& listeElements : ListesAdjacence) {
            if (listeElements.tete->suivant != nullptr) {
                nouvelleListeAdjacence.ajouterElement(listeElements.tete->suivant->element);
            }
            listeElements.ajouterElement(nouvelElement);
        }
        ListesAdjacence.push_back(nouvelleListeAdjacence);
        //faut faire une nouvelle liste d'adjacence ou la tete est ce nouvel element
        //Il faut l'ajouter à la fin de toutes les listes d'adjacence des elements qui vont etre adjacent à ce nouvel element. Normalement puisqu'il y a pas de conflit avec le nouvel element, il y a pas d'element au moment de l'ajout qui n'est pas adjacent au nouvel element.
    }
    int compterElements() {
        return ListesAdjacence.size();
    }
    bool estMarque(const Element& elementMarque) {
        // for (/*const*/ Element* element : ElementsMarques) {
        for (const Element& element : ElementsMarques) {
            if (elementMarque == element) {
                return true;
            }
        }
        // for (int i = 0; i < ElementsMarques.size(); i++) {
        //     if (ElementMarque == ElementsMarques[i]) {
        //         return true;
        //     }
        // }
        // Commentaire a mettre dans le README : L'implementation en commentaire a exactement la meme complexite, mais pour la visibilite on va prioriser l'autre. Ce commentaire s'applique a toute les autres situations du genre dans le travail.
        return false;
    }
    bool sommetsAdjacentsVisites(const Element& sommetCandidat) const {
        for (ListeChainee<Element>& listeElements : ListesAdjacence) {
            if (listeElements.tete->suivant->element == sommetCandidat) {
                listeElements.courant = listeElements.tete;
                while (listeElements.queue != listeElements.courant) {
                    listeElements.courant = listeElements.courant->suivant;
                    if (estMarque(listeElements.courant->element)) {
                        return false;
                    }
                }
                return false; //normalement pas besoin pcq ya deja un autre return false plus bas, mais on le laisse comme ca temporairement pour le deboguage. Faudra le changer.
            }
        }
        std::cout << "le sommet n'a pas ete trouve dans la liste d'adjacence donc il y a forcement "
                     "une erreur de code (a but de deboguage uniquement)\n";
        return false;
    }
    void marquerElement(const Element& elementAMarquer) { //la job de ses deux fonctions pourrait être faite dans les fonctions directement, voir ce qui est mieux
        if (!estMarque(elementAMarquer)) {
            ElementsMarques.push_back(elementAMarquer);
        }
        //si l'element n'est pas deja dans le vecteur d'element marques : l'ajouter
    }
    void enleverMarques() { //la job de ses deux fonctions pourrait être faite dans les fonctions directement, voir ce qui est mieux
        ElementsMarques.clear();
        // if (ElementsMarques.empty()) {
        //     return;
        // }
        // // for (Element* element : ElementsMarques) {
        // for (int i = ElementsMarques.size() - 1; i >= 0; i--) {
        //     delete ElementsMarques[i];
        //     ElementsMarques.pop_back(); //complexite de O(1), mais comme on le fait n fois, complexite de O(n).
        // }
        //si le vecteur d'element marques n'est pas vide : le vider
    }
    /*
     * Les prochaines methodes privees servent à faire des actions sur les aretes pour parcourir le graphe
     */
    std::optional<Arete<Element>> premiereArete(const Element& elementTraite) const {
        for (const ListeChainee<Element>& liste : ListesAdjacence) {
            auto* premier = liste.tete->suivant;
            if (premier != nullptr && premier->element == elementTraite && premier->suivant != nullptr) {
                return Arete<Element>(premier->element, premier->suivant->element);
            }
        }
        return std::nullopt;
        // for (const ListeChainee<Element>& listeElements : ListesAdjacence) {
        //     if (listeElements.tete->suivant != nullptr && listeElements.tete->suivant->element == elementTraite) {
        //         if (listeElements.tete->suivant->suivant != nullptr) {
        //             return Arete<Element>(listeElements.tete->suivant->element,
        //             listeElements.tete->suivant->suivant->element);
        //         }
        //         return Arete<Element>();
        //     }
        // }
        // std::cout << "T'es dans premiereArete. Pas de liste d'adjacence pour cet element T'es pas du tout sense te rendre ici dans le code, y'a une erreur qqpart dans le parcourt du graphe.."; //faire en sorte que si on se rend ici ya un return de qqchose pareil
        // return Arete<Element>(); //Arete d'elements que nous avons defini comme NULL, sensé causer une erreur plus loin.
    }
    bool estArete(const std::optional<Arete<Element>>& areteTraitee) const {
        for (const ListeChainee<Element>& liste : ListesAdjacence) {
            if (liste.tete->suivant == nullptr)
                continue;
            if (!(liste.tete->suivant->element == areteTraitee.value().element1))
                continue;
            NoeudListeChainee<Element>* courant = liste.tete->suivant;
            while (courant != nullptr) {
                if (courant->element == areteTraitee.value().element2)
                    return true;
                courant = courant->suivant;
            }
        }
        return false;
    // }
        // for (const ListeChainee<Element>& listeElements : ListesAdjacence) {
        //     if (listeElements.tete->suivant->element == areteTraitee.element1) {
        //         listeElements.courant = listeElements.tete->suivant;
        //         while (listeElements.courant != nullptr) { //je pense que ca marche pcq le cas ou courant == nullptr est apres etre passe dans la queue car queue->suivant = nullptr. Version precedente while (listeElements.queue != listeElements.courant) {
        //             if (listeElements.courant->element == areteTraitee.element2) {
        //                 return true;
        //             }
        //             listeElements.courant = listeElements.courant->suivant;
        //         }
        //     }
        // }
        // return false;
    }
    std::optional<Arete<Element>> prochaineArete(const std::optional<Arete<Element>>& areteActuelle) const {
        for (const ListeChainee<Element>& liste : ListesAdjacence) {
            auto* premier = liste.tete->suivant;
            if (premier == nullptr || !(premier->element == areteActuelle.value().element1)) {
                continue;
            }
            auto* courant = premier->suivant;
            while (courant != nullptr) {
                if (courant->element == areteActuelle.value().element2) {
                    if (courant->suivant == nullptr) {
                        return std::nullopt;
                    }
                    return Arete<Element>(premier->element, courant->suivant->element);
                }
                courant = courant->suivant;
            }
        }
        return std::nullopt;
        // for (ListeChainee<Element> listeElements : ListesAdjacence) {
        //     if (listeElements.tete->suivant->element == areteActuelle.element1) {
        //         listeElements.courant = listeElements.tete->suivant;
        //         while (listeElements.courant != nullptr) {
        //             if (listeElements.courant->element == areteActuelle.element2) {
        //                 if (listeElements.courant->suivant == nullptr) {
        //                     return Arete<Element>();
        //                 }
        //                 return Arete<Element>(listeElements.tete->suivant->element,
        //             listeElements.courant->suivant->element);
        //             }
        //             listeElements.courant = listeElements.courant->suivant;
        //         }
        //     }
        // }
        // std::cout << "T'es dans prochaineArete. T'es pas du tout sense te rendre ici dans le code, y'a une erreur qqpart dans le parcourt du graphe.."; //faire en sorte que si on se rend ici ya un return de qqchose pareil
        // return Arete<Element>(); //Arete d'elements que nous avons defini comme NULL, sensé causer une erreur plus loin.
    }
    // bool existeChemin(const float carburantVaisseau, const Element& element1, const Element& element2) /*const*/ { //le const depend si on modifie ElementsMarques ou si on le modifie pas
    //     enleverMarques();
    //     std::queue<Element> file; //file d'element ou de pointeur vers des elements ? a determiner
    //     file.push(element1);
    //     marquerElement(element1);
    //     while (!file.empty()) {
    //         Element& elementRetire = file.pop(); //pas sur du &
    //         if (elementRetire == element2 && carburantVaisseau > (std::sqrt())) { //action(s) de prévisite
    //             return true;
    //         }
    //         if
    //         for (Arete<Element>& areteCourante = premiereArete(elementRetire); estArete(areteCourante);
    //             areteCourante = prochaineArete(areteCourante)) {
    //             if (!estMarque(areteCourante.element2)) {
    //                 marquerElement(areteCourante.element2); //tous les /*...*/ sont le mm element
    //                 file.push(areteCourante.element2);
    //             }
    //         }
    //         //action(s) de postvisite
    //     }
    //     return false;
    //
    //
    //     // //action(s) de prévisite :
    //     // //if... jsp ce que je fais la
    //     // //fin action(s) de prévisite
    //     // marquerElement(element1);
    //     // for (/*Edge w = G.firstEdge(v); G.isEdge(w); w = G.next(w)*/) {
    //     //     if () {
    //     //
    //     //         existeChemin(const float carburantVaisseau, const Element& element1, const Element& element2)
    //     //     }
    //     // }
    //     // //j'imagine utilisation de sommetsAdjacentsVisites
    //     // //action(s) de postvisite...
    //     // //fin action(s) de postvisite
    // }
    // const Element& CheminPlusCourt(const float carburantVaisseau, const Element& element1, const Element& element2) /*const*/ { //le const depend si on modifie ElementsMarques ou si on le modifie pas
    //     enleverMarques();
    //     //...
    // }
    // const Element& CheminMoinsDispendieux(const float carburantVaisseau, const Element& element1, const Element& element2) /*const*/ { //le const depend si on modifie ElementsMarques ou si on le modifie pas
    //     enleverMarques();
    //     //...
    // }
    void nouveauConflit(const Element& element1, const Element& element2) /*const*/{ //verifier si on peut vrm mettre const quand on modifie pas le vecteur de liste d'adjacence mais on modifie l'interieur des elements du vecteur de listes d'adjacence
        for (ListeChainee<Element>& liste : ListesAdjacence) {
            const Element& sommet = liste.tete->suivant->element;
            if (sommet == element1) liste.supprimerElement(element2);
            else if (sommet == element2) liste.supprimerElement(element1);
        }
        // for (ListeChainee<Element>& listeElements : ListesAdjacence) {
        //     if (listeElements.tete->suivant->element == element1) {
        //         listeElements.courant = listeElements.tete->suivant->suivant;
        //         while (listeElements.queue != listeElements.courant) {
        //             if (listeElements.courant->element == element2) {
        //                 listeElements.supprimerElement(listeElements.courant->element);
        //             }
        //             listeElements.courant = listeElements.courant->suivant;
        //         }
        //     }
        //     if (listeElements.tete->suivant->element == element2) {
        //         listeElements.courant = listeElements.tete->suivant->suivant;
        //         while (listeElements.queue != listeElements.courant) {
        //             if (listeElements.courant->element == element1) {
        //                 listeElements.supprimerElement(listeElements.courant->element);
        //             }
        //             listeElements.courant = listeElements.courant->suivant;
        //         }
        //     }
        // }
        //parcours les listes d'adjacence et quand la tete est la meme que la tete d'un des element : verifier si l'autre
        //element est la et si oui l'enlever de la liste
    }
    // void delimiterSecteur() { //à renommer et implémenter, pour l'instant jsp trop
    //     enleverMarques();
    //     std::queue<Element> file; //file d'element ou de pointeur vers des elements ? a determiner
    //     const Element& elementDepart = planetes[0]; //Ce n'est pas forcement important par quelle planete on commence, on va commencer par la premiere du vecteur planetes.
    //     file.push(planeteDepart);
    //     grapheDePlanetes.marquerElement(planeteDepart);
    //     while (!file.empty()) {
    //         Planete& planeteRetire = file.front(); //pas sur du &
    //         file.pop();
    //         //action(s) de previsite
    //         for (Arete<Planete> areteCourante = grapheDePlanetes.premiereArete(planeteRetire); grapheDePlanetes.estArete(areteCourante);
    //             areteCourante = grapheDePlanetes.prochaineArete(areteCourante)) {
    //             if (!grapheDePlanetes.estMarque(areteCourante.element2)) {
    //                 grapheDePlanetes.marquerElement(areteCourante.element2); //tous les /*...*/ sont le mm element
    //                 file.push(areteCourante.element2);
    //             }
    //             }
    //         //action(s) de postvisite
    //     }
    // }
};
