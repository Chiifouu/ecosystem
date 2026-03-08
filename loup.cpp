#include "loup.hpp"
#include "univers.hpp"
#include "mouton.hpp" // facultatif, mais utile pour tests de type
#include <cstdlib>

Loup::Loup(int x, int y, bool sexe)
    : Animal(x, y, sexe) {}

void Loup::vivre(Univers& univers) {
    age++;
    faim++;
    setBouge(false);

    // Mort par faim
    if (faim >= 10) {
        univers.supprimerAnimal(this);
        return;
    }

    // Mort par vieillesse
    if (age >= 60) {
        univers.supprimerAnimal(this);
        return;
    }
}


void Loup::deplacer(Univers& univers) {
    // 1. Cherche un mouton adjacent
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nx = getX() + dx;
            int ny = getY() + dy;

            if (univers.estValide(nx, ny)) {
                Animal* cible = univers.getCase(nx, ny).occupant;
                if (cible && cible->symbole() == 'M') {
                    // Manger le mouton
                    univers.supprimerAnimal(cible);
                    univers.deplacerAnimal(this, nx, ny);
                    faim = 0; // rassasié
                    setBouge(true);
                    return;
                }
            }
        }
    }

    // 2. Sinon déplacement aléatoire classique
    int dx = (std::rand() % 3) - 1;
    int dy = (std::rand() % 3) - 1;
    int nx = getX() + dx;
    int ny = getY() + dy;

    if (univers.estValide(nx, ny) && univers.getCase(nx, ny).estLibre()) {
        univers.deplacerAnimal(this, nx, ny);
        setBouge(true);
    }
}

void Loup::reproduire(Univers& univers) {
    // Copie exacte de Mouton::reproduire, mais avec :
    // symbole() == 'L' et new Loup(...) au lieu de Mouton
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nx = getX() + dx;
            int ny = getY() + dy;

            if (univers.estValide(nx, ny)) {
                Animal* voisin = univers.getCase(nx, ny).occupant;
                if (voisin && voisin->symbole() == 'L' && voisin->getSexe() != this->getSexe()) {
                    std::vector<std::pair<int, int>> libres;
                    for (int ddx = -1; ddx <= 1; ++ddx) {
                        for (int ddy = -1; ddy <= 1; ++ddy) {
                            int xx = getX() + ddx;
                            int yy = getY() + ddy;
                            if (univers.estValide(xx, yy) && univers.getCase(xx, yy).estLibre()) {
                                libres.emplace_back(xx, yy);
                            }
                        }
                    }

                    if (!libres.empty()) {
                        auto [bx, by] = libres[std::rand() % libres.size()];
                        bool sexeBebe = std::rand() % 2;
                        Loup* bebe = new Loup(bx, by, sexeBebe);
                        univers.ajouterAnimal(bebe);
                    }

                    return;
                }
            }
        }
    }
}


char Loup::symbole() const {
    return 'L';
}
