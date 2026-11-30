#pragma once
#include <iostream>

using namespace std;

// małe typy pomocnicze (same dane, prawie bez logiki):


// enumy: Przedmiot, Poziom, StatusLekcji
enum class Przedmiot {
    Matematyka, Informatyka, Fizyka
};

enum class Poziom {
    Podstawowa, SredniaPodstawa, SredniaRozszerzenie 
};

enum class StatusLekcji {
    Zaplanowana, Odbyta, Odwolana 
};

// Kompetencja: przedmiot + poziom
struct Kompetencja {
    Przedmiot przedmiot;
    Poziom poziom;

    // porownanie - flaga kompetencji
    bool operator==(const Kompetencja& inny) const;
};

// Termin: dzień, godzina, długość; operatory ==, <, <<
struct Termin {
    int dzien, godzina, dlugosc;

    // porownuje czy terminy są równe
    bool operator==(const Termin& inny) const;
    // sprawdza, który termin jest wcześniejszy
    bool operator<(const Termin& inny) const;
};
// wypisanie struktury termin
ostream& operator<<(ostream& os, const Termin& t);

// Lekcja: uczeń, korepetytor, termin, typ, tydzień, status
// informuje kto, z kim, kiedy, czego się uczy, czy lekcja sie odbyłą
struct Lekcja {
    int uczenId, korepetytorId;
    Termin termin;
    int tydzien;
    Kompetencja typ;
    StatusLekcji status;
};

// wyjątki: KolizjaTerminu, NieprawidlowaKwota
class KolizjaTerminu {};
class NieprawidlowaKwota {};