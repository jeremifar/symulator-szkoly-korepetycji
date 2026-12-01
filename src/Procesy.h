// procesy zarządzające szkołą:
//  - Proces: baza, trzyma referencję do Szkoły
//  - Koordynator: wszystkieOsoby(), dopasuj() ucznia do korepetytora (grafik)
//  - Ksiegowy: saldo(okres), dluznicy() (finanse)
#pragma once
#include <iostream>
#include <vector>
#include "Szkola.h"

using namespace std;

class Proces {
    protected:
        Szkola& szkola;
    public:
        Proces(Szkola& s);
        virtual ~Proces() = default;
};

class Koordynator : public Proces {
    public:
        Koordynator(Szkola& s);

        // zwraca liste wskaznikow do obiektow klasy Osoba
        vector<const Osoba*> wszystkieOsoby() const;
        bool dopasuj(int uczenId, const Termin& t);
        void zmienStatusLekcji(int uczenId, const Termin& t, StatusLekcji nowyStatus);
};

class Ksiegowy : public Proces {
    public:
        Ksiegowy(Szkola& s);

        int saldo(int okres) const;
        // zwraca liste wskaznikow do obiektow klasy Uczen
        vector<const Uczen*> dluznicy() const;
        void zaksiegujWplate(int uczenId, int kwotaGrosze);
};