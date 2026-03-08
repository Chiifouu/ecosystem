#include <iostream>
#include <cstdlib>
#include <ctime>
#include "univers.hpp"
#include "mouton.hpp"
#include "loup.hpp"


int main() {
    std::srand(std::time(nullptr));

    const int largeur = 10;
    const int hauteur = 6;
    const int nbMoutons = 5;

    Univers univers(largeur, hauteur);

    // Ajouter des moutons à des positions aléatoires
    for (int i = 0; i < nbMoutons; ++i) {
        int x, y;
        do {
            x = std::rand() % largeur;
            y = std::rand() % hauteur;
        } while (!univers.getCase(x, y).estLibre());

        bool sexe = std::rand() % 2; // 0 ou 1
        Mouton* m = new Mouton(x, y, sexe);
        univers.ajouterAnimal(m);
    }

    const int nbLoups = 3;

    for (int i = 0; i < nbLoups; ++i) {
        int x, y;
        do {
            x = std::rand() % largeur;
            y = std::rand() % hauteur;
        } while (!univers.getCase(x, y).estLibre());

        bool sexe = std::rand() % 2;
        Loup* l = new Loup(x, y, sexe);
        univers.ajouterAnimal(l);
}


    // Boucle de simulation
    for (int tour = 1; tour <= 10; ++tour) {
        univers.afficher();
        univers.tour();
}


    return 0;
}
