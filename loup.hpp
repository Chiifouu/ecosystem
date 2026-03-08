#ifndef LOUP_HPP
#define LOUP_HPP

#include "animal.hpp"

class Loup : public Animal {
public:
    Loup(int x, int y, bool sexe);

    void vivre(Univers& univers) override;
    void deplacer(Univers& univers) override;
    char symbole() const override;
};

#endif
