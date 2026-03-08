#include "mouton.hpp"
#include "univers.hpp"
#include <cstdlib>

Mouton::Mouton(int x, int y, bool sexe)
    : Animal(x, y, sexe) {}

void Mouton::vivre(Univers& univers) {
    age++;
    faim++;
    setBouge(false);
    reproduire(univers);

    // Mort par faim
    if (faim >= 5) {
        univers.supprimerAnimal(this);
        return;
    }

    // Mort par vieillesse
    if (age >= 50) {
        univers.supprimerAnimal(this);
        return;
    }

    // On ajoutera plus tard : manger herbe, reproduction…
}


void Mouton::deplacer(Univers& univers) {
    // Déplacement aléatoire simple (à améliorer)
    int dx = (std::rand() % 3) - 1; // -1, 0 ou 1
    int dy = (std::rand() % 3) - 1;

    int nx = getX() + dx;
    int ny = getY() + dy;

    // Vérification des limites et déplacement
    if (univers.estValide(nx, ny) && univers.getCase(nx, ny).estLibre()) {
        univers.deplacerAnimal(this, nx, ny);
        setBouge(true);
    }
}
void Mouton::reproduire(Univers& univers) {
    // Cherche un partenaire adjacent
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nx = getX() + dx;
            int ny = getY() + dy;

            if (univers.estValide(nx, ny)) {
                Animal* voisin = univers.getCase(nx, ny).occupant;
                if (voisin && voisin->symbole() == 'M' && voisin->getSexe() != this->getSexe()) {
                    // Cherche une case libre autour du mouton mère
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
                        Mouton* bebe = new Mouton(bx, by, sexeBebe);
                        univers.ajouterAnimal(bebe);
                    }

                    return; // une seule reproduction max
                }
            }
        }
    }
}

char Mouton::symbole() const {
    return 'M';
}
