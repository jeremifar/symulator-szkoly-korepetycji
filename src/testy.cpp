#include <iostream>
#include "Typy.h"
#include "Osoby.h"
using namespace std;

// Wypisuje [OK] albo [BLAD], zeby od razu bylo widac, co dziala.
void sprawdz(bool warunek, const string& opis) {
    cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << endl;
}

void testTermin() {
    cout << "--- Termin ---" << endl;
    Termin a = {1, 16, 60};
    Termin b = {1, 16, 90};
    Termin c = {2, 8, 60};
    sprawdz(a == b, "ten sam dzien i godzina to rowne terminy");
    sprawdz(!(a == c), "rozne terminy nie sa rowne");
    sprawdz(a < c, "dzien 1 godz. 16 jest przed dniem 2 godz. 8");
    sprawdz(!(c < a), "dzien 2 godz. 8 nie jest przed dniem 1 godz. 16");
}

void testKorepetytor() {
    cout << "--- Korepetytor ---" << endl;
    Kompetencja mat = {Przedmiot::Matematyka, Poziom::SredniaRozszerzenie};
    Kompetencja inf = {Przedmiot::Informatyka, Poziom::Podstawowa};

    Korepetytor k(1, "Jan", "Kowalski", 6000);
    k.dodajKompetencje(mat);
    sprawdz(k.uczy(mat), "uczy tego, co dodano");
    sprawdz(!k.uczy(inf), "nie uczy tego, czego nie dodano");
    sprawdz(k.getStawka() == 6000, "stawka z konstruktora");

    k.setStawka(7000);
    sprawdz(k.getStawka() == 7000, "setStawka zmienia stawke");

    bool zlapano = false;
    try { k.setStawka(0); } catch (NieprawidlowaKwota&) { zlapano = true; }
    sprawdz(zlapano, "setStawka(0) rzuca NieprawidlowaKwota");
}

void testUczen() {
    cout << "--- Uczen ---" << endl;
    Kompetencja mat = {Przedmiot::Matematyka, Poziom::SredniaRozszerzenie};
    Uczen u(2, "Anna", "Nowak", mat);

    sprawdz(u.getSaldo() == 0, "nowy uczen ma saldo 0");
    u.wplac(10000);
    sprawdz(u.getSaldo() == 10000, "wplac(10000) zwieksza saldo");
    u.obciaz(4000);
    sprawdz(u.getSaldo() == 6000, "obciaz(4000) zmniejsza saldo");
    u.obciaz(8000);
    sprawdz(u.getSaldo() < 0, "saldo ponizej zera = dluznik");

    bool zlapano = false;
    try { u.wplac(-5); } catch (NieprawidlowaKwota&) { zlapano = true; }
    sprawdz(zlapano, "wplac(-5) rzuca NieprawidlowaKwota");
}

void testKalendarz() {
    cout << "--- Kalendarz ---" << endl;
    Korepetytor k(1, "Jan", "Kowalski", 6000);
    Termin t = {1, 16, 60};

    sprawdz(k.czyWolny(t), "termin na poczatku jest wolny");
    k.zarezerwuj(t);
    sprawdz(!k.czyWolny(t), "po rezerwacji termin jest zajety");

    bool zlapano = false;
    try { k.zarezerwuj(t); } catch (KolizjaTerminu&) { zlapano = true; }
    sprawdz(zlapano, "druga rezerwacja tego samego terminu rzuca KolizjaTerminu");

    Termin inny = {2, 8, 60};
    sprawdz(k.czyWolny(inny), "inny termin nadal jest wolny");
}

void testPolimorfizm() {
    cout << "--- Polimorfizm: oplataZaOkres ---" << endl;
    Kompetencja mat = {Przedmiot::Matematyka, Poziom::SredniaRozszerzenie};
    Uczen u(2, "Anna", "Nowak", mat);
    Korepetytor k(1, "Jan", "Kowalski", 6000);

    // 3 lekcje zaplanowane w tygodniu 1: jeszcze nic sie nie odbylo
    for (int i = 0; i < 3; i++) {
        Lekcja l = {2, 1, {i, 10, 60}, 1, mat, StatusLekcji::Zaplanowana};
        u.dodajLekcje(l);
        k.dodajLekcje(l);
    }
    Osoba* osoby[2] = {&u, &k};   // wskazniki na klase bazowa
    sprawdz(osoby[0]->oplataZaOkres(10000, 1) == 0, "uczen: zaplanowane lekcje nie generuja oplaty");

    // oznaczamy 3 lekcje jako odbyte
    for (int i = 0; i < 3; i++) {
        Termin t = {i, 10, 60};
        u.ustawStatusLekcji(t, 1, StatusLekcji::Odbyta);
        k.ustawStatusLekcji(t, 1, StatusLekcji::Odbyta);
    }
    sprawdz(osoby[0]->oplataZaOkres(10000, 1) == 30000, "uczen: 3 lekcje po 100 zl, bez znizki");
    sprawdz(osoby[1]->oplataZaOkres(10000, 1) == -18000, "korepetytor: 3 lekcje po 60 zl, ujemna (koszt)");

    // czwarta lekcja: uczen dostaje znizke 10%
    Lekcja l4 = {2, 1, {3, 10, 60}, 1, mat, StatusLekcji::Odbyta};
    u.dodajLekcje(l4);
    k.dodajLekcje(l4);
    sprawdz(osoby[0]->oplataZaOkres(10000, 1) == 36000, "uczen: 4 lekcje, znizka 10% (36000)");
    sprawdz(osoby[1]->oplataZaOkres(10000, 1) == -24000, "korepetytor: 4 lekcje (-24000)");

    // inny tydzien: brak lekcji
    sprawdz(osoby[0]->oplataZaOkres(10000, 2) == 0, "tydzien 2 bez lekcji daje 0");
}

int main() {
    testTermin();
    testKorepetytor();
    testUczen();
    testKalendarz();
    testPolimorfizm();
    return 0;
}