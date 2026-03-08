#ifndef ANIMAL_HPP
#define ANIMAL_HPP

class Univers; // Déclaration anticipée

class Animal {
protected:
    int x, y;
    int age;
    int faim;
    bool sexe; // false = femelle, true = mâle
    bool aBougeCeTour;

public:
    Animal(int x, int y, bool sexe);

    virtual ~Animal() = default;

    virtual void vivre(Univers& univers) = 0;
    virtual void deplacer(Univers& univers) = 0;
    virtual void reproduire(Univers& univers) = 0;
    virtual char symbole() const = 0;

    int getX() const;
    int getY() const;
    void setPosition(int nx, int ny);
    bool getSexe() const;
    bool aBouge() const;
    void setBouge(bool b);
};

#endif
