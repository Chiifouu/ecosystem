#include "univers.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype> 

Univers::Univers(int largeur, int hauteur)
    : largeur(largeur), hauteur(hauteur), grille(hauteur, std::vector<Case>(largeur)) {}

Univers::~Univers() {
    for (Animal* a : animaux) {
        delete a;
    }
}

Case& Univers::getCase(int x, int y) {
    return grille[y][x];
}

bool Univers::estValide(int x, int y) const {
    return x >= 0 && x < largeur && y >= 0 && y < hauteur;
}

void Univers::ajouterAnimal(Animal* a) {
    animaux.push_back(a);
    getCase(a->getX(), a->getY()).occupant = a;
}

void Univers::deplacerAnimal(Animal* a, int nx, int ny) {
    getCase(a->getX(), a->getY()).occupant = nullptr;
    getCase(nx, ny).occupant = a;
    a->setPosition(nx, ny);
}

void Univers::tour() {
    for (Animal* a : animaux) {
        if (!a->aBouge()) {
            a->deplacer(*this);
            a->vivre(*this);
        }
    }

    // Réinitialiser les drapeaux de mouvement
    for (Animal* a : animaux) {
        a->setBouge(false);
    }
}

void Univers::supprimerAnimal(Animal* a) {
    getCase(a->getX(), a->getY()).occupant = nullptr;
    // Retire l’animal du vecteur
    animaux.erase(
        std::remove(animaux.begin(), animaux.end(), a),
        animaux.end()
    );
    delete a;
}


void Univers::afficher() const {
    // En-têtes des colonnes
    std::cout << "  ";
    for (int x = 0; x < largeur; ++x) {
        std::cout << " " << x+1 << " ";
    }
    std::cout << "\n  +";
    for (int x = 0; x < largeur; ++x) {
        std::cout << "---+";
    }
    std::cout << "\n";

    // Contenu des lignes
    for (int y = 0; y < hauteur; ++y) {
        char ligne = 'A' + y;
        std::cout << ligne << " |";
        for (int x = 0; x < largeur; ++x) {
            const Case& c = grille[y][x];
            if (c.occupant)
                std::cout << " " << c.occupant->symbole() << " |";
            else if (c.herbe)
                std::cout << " H |";
            else if (c.selsMineraux)
                std::cout << " S |";
            else
                std::cout << "   |";
        }
        std::cout << "\n  +";
        for (int x = 0; x < largeur; ++x) {
            std::cout << "---+";
        }
        std::cout << "\n";
    }

    // Compte final des animaux
    int nbLoups = 0;
    int nbMoutons = 0;
    for (const Animal* a : animaux) {
        if (a->symbole() == 'M') nbMoutons++;
        if (a->symbole() == 'L') nbLoups++;
    }

    std::cout << "Tour " << " | Loups : " << nbLoups << " | Moutons : " << nbMoutons << "\n";
}