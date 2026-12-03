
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
    std::vector<Element> ElementsMarques; //voir si on l'utilise, irait avec marquerElement et enlevermarques si c'est le cas. En vrai jpense que juste on va trouver un moyen de marquer localement à chaque méthode.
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
    void marquerElement(const Element& nouvelElement) { //la job de ses deux fonctions pourrait être faite dans les fonctions directement, voir ce qui est mieux

    }
    void enlevermarques(const Element& nouvelElement) { //la job de ses deux fonctions pourrait être faite dans les fonctions directement, voir ce qui est mieux

    }
    bool existeChemin(const float carburantVaisseau, const Element& element1, const Element& element2) const { //méthode qui parcourt le graphe

    }
    const Element& CheminPlusCourt(const float carburantVaisseau, const Element& element1, const Element& element2) const { //méthode qui parcourt le graphe

    }
    const Element& CheminMoinsDispendieux(const float carburantVaisseau, const Element& element1, const Element& element2) const { //méthode qui parcourt le graphe

    }
    void methodeDesSecteurs() { //à renommer et implémenter, pour l'instant jsp trop

    }
};
