#include <iostream>
#include "Typy.h"

using namespace std;

// Termin:
bool Termin::operator==(const Termin& inny) const {
    return dzien == inny.dzien && godzina == inny.godzina;
}

bool Termin::operator<(const Termin& inny) const {
    if (dzien != inny.dzien) {
        return dzien < inny.dzien;
    }
    return godzina < inny.godzina;
}

ostream& operator<<(ostream& os, const Termin& t) {
    os << "dzien " << t.dzien << ", godz. " << t.godzina
       << " (" << t.dlugosc << " min)";
    return os;
}

// Kompetencja:
bool Kompetencja::operator==(const Kompetencja& inny) const{
    return przedmiot == inny.przedmiot && poziom == inny.poziom;
}

