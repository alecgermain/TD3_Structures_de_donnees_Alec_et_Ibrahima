
#pragma once
#include <vector>
#include <queue>

template <typename Element> //dans le contexte de notre travail, les elements vont toujours etre des planetes je crois
struct NoeudListeChainee {
    Element element; //faut créer explicitement element (avec le constructeur)
    NoeudListeChainee *suivant;
    //on aura surement besoin de juste un des deux constructeurs mais pour l'instant je mets les deux.
    NoeudListeChainee(const Element &infoElement, NoeudListeChainee *noeudSuivant = nullptr) : element(infoElement),
        suivant(noeudSuivant) {}
    NoeudListeChainee(NoeudListeChainee *noeudSuivant = nullptr) : suivant(noeudSuivant) {}
    NoeudListeChainee(const NoeudListeChainee& noeudCopy) = delete; //Eviter la copie des noeuds evite beaucoup de problemes potentiels.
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
    void ajouterElement(const Element& nouvelElement) {
        queue = queue->suivant = new NoeudListeChainee<Element>(nouvelElement);
    }
    void supprimerElement(const Element& elementASupprimer) {
        courant = tete;
        while (courant->suivant != queue) {
            if (courant->suivant->element == elementASupprimer) {
                courant->suivant = courant->suivant->suivant;
                delete courant->suivant;
            }
            courant = courant->suivant;
        }
        if (/*courant->suivant == queue && */courant->suivant->element == elementASupprimer) {
            // NoeudListeChainee<Element> temp =
            queue = courant;
            delete courant->suivant;
        }
    }
    //besoin d'autre chose ?
};

template <typename Element>
struct Arrete {
    Element element1;  // NoeudListeChainee<Element> noeudElement1;
    Element element2;  // NoeudListeChainee<Element> noeudElement2;
    Arrete(const Element& premierElement, const Element& deuxiemeElement) :  // Arrete(const NoeudListeChainee<Element>& premierNoeudElement, const NoeudListeChainee<Element>& deuxiemeNoeudElement) :
        element1(premierElement), element2(deuxiemeElement) {}  //      noeudElement1(premierNoeudElement), noeudElement2(deuxiemeNoeudElement) {}
};

//A mettre dans le README : choix de parcours en profondeur (DFS), car utilisation d'un vecteur pour regrouper les elements marques et dans l'utilisation d'un vecteur, la suppression ou l'ajout a la fin est de complexite constante, alors que l'ajout ou la suppression au debut est de complexite O(n). Evidemment, la recherche en profondeur utilise une pile (Last in first out) alors que la recherche en largeur aurait impliquee l'utilisation d'une file (First in first out). L'utilisation d'une pile permet de remplir le vecteur en O(1) et le vider en O(n), alors que l'utilisation d'une file nous permettrait quand meme de le remplir en O(1), mais de le vider en O(n^2). (A revoir)
//en fait je crois que liste d'adjacence = plus facile de faire recherche en longueur et matrice d'adjacence = bien pour faire recherche en largeur, alors j'ai l'impression que c mieux de tenter recherche en largeur legit. Aussi en relisant g l'impression que c'est de la bullshit ce que j'ai ecrit en haut. ca a pas rapport nan ?
template <typename Element>
class Graphe {
    std::vector<ListeChainee<Element>> ListesAdjacence;
    std::vector<Element*> ElementsMarques; //voir si on l'utilise, irait avec marquerElement et enlevermarques si c'est le cas. En vrai jpense que juste on va trouver un moyen de marquer localement à chaque méthode.
    bool estMarque(const Element& ElementMarque) {
        // for (/*const*/ Element* element : ElementsMarques) {
        for (const Element* element : ElementMarque) {
            if (ElementMarque == *element) {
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
    void marquerElement(const Element& ElementAMarquer) { //la job de ses deux fonctions pourrait être faite dans les fonctions directement, voir ce qui est mieux
        if (!estMarque()) {
            Element* ptrElementAMarquer = &ElementAMarquer;
            ElementsMarques.push_back(ptrElementAMarquer);
        }
        //si l'element n'est pas deja dans le vecteur d'element marques : l'ajouter
    }
    void enleverMarques() { //la job de ses deux fonctions pourrait être faite dans les fonctions directement, voir ce qui est mieux
        if (ElementsMarques.empty()) {
            return;
        }
        // for (Element* element : ElementsMarques) {
        for (int i = ElementsMarques.size() - 1; i >= 0; i--) {
            delete ElementsMarques[i];
            ElementsMarques.pop_back(); //complexite de O(1), mais comme on le fait n fois, complexite de O(n).
        }
        //si le vecteur d'element marques n'est pas vide : le vider
    }
    /*
     * Les prochaines methodes privees servent à faire des actions sur les arretes pour parcourir le graphe
     */
    Arrete<Element>& premiereArrete(const Element& elementTraite) const {
        for (ListeChainee<Element>& listeElements : ListesAdjacence) {
            if (listeElements.tete->suivant->element == elementTraite) {
                return Arrete<Element>(listeElements.tete->suivant->element,
                    listeElements.tete->suivant->suivant->element);
            }
        }
    }
    bool estArrete(const Arrete<Element>& arreteTraitee) const {
        if (arrete)
    }
    Arrete<Element>& prochaineArrete(Arrete<Element>) const {

    }
public:
    Graphe() = default;
    ~Graphe() {
        for (int i = 0; i < ElementsMarques.size(); i++) {
            delete ElementsMarques[i];
        }
        //Normalement la destruction de ListesAdjacence se fait tres bien toute seule en appelant pour chaque element du vecteur le ~ListeChainee() que j'ai implemente.
    }
    void ajouterElement(const Element& nouvelElement) {
        ListeChainee<Element> nouvelleListeAdjacence = ListeChainee<Element>();
        nouvelleListeAdjacence.ajouterElement(nouvelElement);
        for (ListeChainee<Element>& listeElements : ListesAdjacence) {
            nouvelleListeAdjacence.ajouterElement(listeElements.tete->suivant->element);
            listeElements.ajouterElement(nouvelElement);
        }
        //faut faire une nouvelle liste d'adjacence ou la tete est ce nouvel element
        //Il faut l'ajouter à la fin de toutes les listes d'adjacence des elements qui vont etre adjacent à ce nouvel element. Normalement puisqu'il y a pas de conflit avec le nouvel element, il y a pas d'element au moment de l'ajout qui n'est pas adjacent au nouvel element.
    }
    bool existeChemin(const float carburantVaisseau, const Element& element1, const Element& element2) /*const*/ { //le const depend si on modifie ElementsMarques ou si on le modifie pas
        enleverMarques();
        std::queue<Element> file; //file d'element ou de pointeur vers des elements ? a determiner
        file.push(element1);
        marquerElement(element1);
        while (!file.empty()) {
            Element& elementRetire = file.pop(); //pas sur du &
            //action(s) de prévisite
            for (NoeudListeChainee<Element>& noeudCourant =  ; ; elementCourant = ) {
                if (!estMarque(/*...*/)) {
                    marquerElement(/*...*/); //tous les /*...*/ sont le mm element
                    file.push(/*...*/);
                }
            }
            //action(s) de postvisite
        }

        
        // //action(s) de prévisite :
        // //if... jsp ce que je fais la
        // //fin action(s) de prévisite
        // marquerElement(element1);
        // for (/*Edge w = G.firstEdge(v); G.isEdge(w); w = G.next(w)*/) {
        //     if () {
        //
        //         existeChemin(const float carburantVaisseau, const Element& element1, const Element& element2)
        //     }
        // }
        // //j'imagine utilisation de sommetsAdjacentsVisites
        // //action(s) de postvisite...
        // //fin action(s) de postvisite
    }
    const Element& CheminPlusCourt(const float carburantVaisseau, const Element& element1, const Element& element2) /*const*/ { //le const depend si on modifie ElementsMarques ou si on le modifie pas
        enleverMarques();
        //...
    }
    const Element& CheminMoinsDispendieux(const float carburantVaisseau, const Element& element1, const Element& element2) /*const*/ { //le const depend si on modifie ElementsMarques ou si on le modifie pas
        enleverMarques();
        //...
    }
    void nouveauConflit(const Element& element1, const Element& element2) /*const*/{ //verifier si on peut vrm mettre const quand on modifie pas le vecteur de liste d'adjacence mais on modifie l'interieur des elements du vecteur de listes d'adjacence
        for (ListeChainee<Element>& listeElements : ListesAdjacence) {
            if (listeElements.tete->suivant->element == element1) {
                listeElements.courant = listeElements.tete->suivant->suivant;
                while (listeElements.queue != listeElements.courant) {
                    if (listeElements.courant->element == element2) {
                        listeElements.supprimerElement(listeElements.courant->element);
                    }
                    listeElements.courant = listeElements.courant->suivant;
                }
            }
            if (listeElements.tete->suivant->element == element2) {
                listeElements.courant = listeElements.tete->suivant->suivant;
                while (listeElements.queue != listeElements.courant) {
                    if (listeElements.courant->element == element1) {
                        listeElements.supprimerElement(listeElements.courant->element);
                    }
                    listeElements.courant = listeElements.courant->suivant;
                }
            }
        }
        //parcours les listes d'adjacence et quand la tete est la meme que la tete d'un des element : verifier si l'autre
        //element est la et si oui l'enlever de la liste
    }
    void methodeDesSecteurs() { //à renommer et implémenter, pour l'instant jsp trop
        //...
    }
};
