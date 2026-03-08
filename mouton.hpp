#ifndef MOUTON_HPP
#define MOUTON_HPP

#include "animal.hpp"

class Mouton : public Animal {
public:
    Mouton(int x, int y, bool sexe);

    void vivre(Univers& univers) override;
    void deplacer(Univers& univers) override;
    char symbole() const override;
};

#endif
