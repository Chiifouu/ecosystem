#ifndef CASE_HPP
#define CASE_HPP

class Animal; // Déclaration anticipée

class Case {
public:
    bool herbe;
    bool selsMineraux;
    Animal* occupant;

    Case();

    bool estLibre() const;
};

#endif
