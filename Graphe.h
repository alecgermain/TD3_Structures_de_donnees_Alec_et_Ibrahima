
#pragma once
#include <vector>
#include <queue>
#include <cmath>
#include <optional>


template <typename Element>
struct NoeudListeChainee {
    Element element;
    NoeudListeChainee *suivant;
    NoeudListeChainee(const Element &infoElement, NoeudListeChainee *noeudSuivant = nullptr) : element(infoElement),
        suivant(noeudSuivant) {}
    NoeudListeChainee(NoeudListeChainee *noeudSuivant = nullptr) : suivant(noeudSuivant) {}
    NoeudListeChainee(const NoeudListeChainee& noeudCopy) = delete; //Eviter la copie des noeuds evite beaucoup de problemes potentiels.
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
    }
};

template <typename Element>
struct Arete {
    Element element1;
    Element element2;
    Arete() : element1(), element2() {}
    Arete(const Element& premierElement, const Element& deuxiemeElement) :
        element1(premierElement), element2(deuxiemeElement) {}
};

//A mettre dans le README : choix de parcours en profondeur (DFS), car utilisation d'un vecteur pour regrouper les elements marques et dans l'utilisation d'un vecteur, la suppression ou l'ajout a la fin est de complexite constante, alors que l'ajout ou la suppression au debut est de complexite O(n). Evidemment, la recherche en profondeur utilise une pile (Last in first out) alors que la recherche en largeur aurait impliquee l'utilisation d'une file (First in first out). L'utilisation d'une pile permet de remplir le vecteur en O(1) et le vider en O(n), alors que l'utilisation d'une file nous permettrait quand meme de le remplir en O(1), mais de le vider en O(n^2). (A revoir)
template <typename Element>
class Graphe {
    std::vector<ListeChainee<Element>> ListesAdjacence;
    std::vector<Element> ElementsMarques;
public:
    Graphe() = default;
    ~Graphe() = default;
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
    }
    int compterElements() {
        return ListesAdjacence.size();
    }
    bool estMarque(const Element& elementMarque) {
        for (const Element& element : ElementsMarques) {
            if (elementMarque == element) {
                return true;
            }
        }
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
                return false;
            }
        }
        std::cout << "le sommet n'a pas ete trouve dans la liste d'adjacence donc il y a forcement "
                     "une erreur de code (a but de deboguage uniquement)\n";
        return false;
    }
    void marquerElement(const Element& elementAMarquer) {
        if (!estMarque(elementAMarquer)) {
            ElementsMarques.push_back(elementAMarquer);
        }
    }
    void enleverMarques() {
        ElementsMarques.clear();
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
    }
    bool estArete(const std::optional<Arete<Element>>& areteTraitee) const {
        if (!areteTraitee.has_value()) {
            return false;
        }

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
    }
    std::optional<Arete<Element>> prochaineArete(const std::optional<Arete<Element>>& areteActuelle) const {
        if (!areteActuelle.has_value())
            return std::nullopt;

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
    }
    void nouveauConflit(const Element& element1, const Element& element2) {
        for (ListeChainee<Element>& liste : ListesAdjacence) {
            if (liste.tete->suivant == nullptr) {
                continue;
            }
            const Element& sommet = liste.tete->suivant->element;
            if (sommet == element1) liste.supprimerElement(element2);
            else if (sommet == element2) liste.supprimerElement(element1);
        }
    }
};