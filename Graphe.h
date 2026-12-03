
#pragma once
#include <vector>

template <typename Element> //dans le contexte de notre travail, les elements vont toujours etre des planetes je crois
struct NoeudListeChainee {
    Element element;
    NoeudListeChainee *suivant;
    //on aura surement besoin de juste un des deux constructeurs mais pour l'instant je mets les deux.
    NoeudListeChainee(const Element &infoElement, NoeudListeChainee *noeudSuivant = nullptr) : element(infoElement),
        suivant(noeudSuivant) {}
    NoeudListeChainee(NoeudListeChainee *noeudSuivant = nullptr) : suivant(noeudSuivant) {}
};

template <typename Element> //le template est utilisé de la même manière que dans la structure des noeuds, pour garder l'aspect générique de la structure.
struct ListeChainee {
    NoeudListeChainee<Element>* teteListeChainee;
    NoeudListeChainee<Element>* queueListeChainee;
    NoeudListeChainee<Element>* courantListeChainee;
    ListeChainee() {
        teteListeChainee = queueListeChainee = courantListeChainee = new NoeudListeChainee<Element>();
    }
    ~ListeChainee() {
        while (teteListeChainee != nullptr) {
            courantListeChainee = teteListeChainee;
            teteListeChainee = teteListeChainee->suivant;
            delete courantListeChainee;
        }
    }
    void ajouterElement(const Element& element) {
        queueListeChainee = queueListeChainee->suivant = new NoeudListeChainee<Element>(element);
    }
    //besoin d'autre chose ?
};

template <typename Element>
class Graphe {
    std::vector<ListeChainee<Element>*> ListesAdjacence;
public:
    Graphe() = default;
    ~Graphe() {
        for (int i = 0; i < ListesAdjacence.size(); i++) {
            delete ListesAdjacence[i];
        }
    }
    void ajouterElement(const Element& nouvelElement) {
        //faut faire une nouvelle liste d'adjacence ou la tete est ce nouvel element + il faut l'ajouter à
        //la fin de toutes les listes d'adjacence des elements qui vont etre adjacent à ce nouvel element.
    }
};
