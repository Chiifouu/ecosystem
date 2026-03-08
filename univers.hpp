#ifndef UNIVERS_HPP
#define UNIVERS_HPP

#include <vector>
#include "case.hpp"
#include "animal.hpp"

class Univers {
private:
    int largeur;
    int hauteur;
    std::vector<std::vector<Case>> grille;
    std::vector<Animal*> animaux;

public:
    Univers(int largeur, int hauteur);

    ~Univers();

    Case& getCase(int x, int y);
    bool estValide(int x, int y) const;

    void ajouterAnimal(Animal* a);
    void deplacerAnimal(Animal* a, int nx, int ny);
    void supprimerAnimal(Animal* a);
    void tour(); // exécute un tour complet
    void afficher() const;
};

#endif
