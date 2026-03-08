#include "case.hpp"

Case::Case() : herbe(true), selsMineraux(false), occupant(nullptr) {}

bool Case::estLibre() const {
    return occupant == nullptr;
}
