#include "Procesy.h"
#include "Szkola.h"
#include <vector>

using namespace std;

// Proces:
Proces::Proces(Szkola& s) : szkola(s) {}

// Koordynator:
Koordynator::Koordynator(Szkola& s) : Proces(s) {}

vector<const Osoba*> Koordynator::wszystkieOsoby() const {
    vector<const Osoba*> wynik;

    // referencja do listy uczniow
    const vector<Uczen>& uczniowie = szkola.getUczniowie();
    for (int i = 0; i < uczniowie.size(); i++) {
        wynik.push_back(&uczniowie[i]);
        // pobranie adresu wskaznika i wrzucenie go na koniec listy
    }

    const vector<Korepetytor>& korepetytorzy = szkola.getKorepetytorzy();
    for (int i = 0; i < korepetytorzy.size(); i++) {
        wynik.push_back(&korepetytorzy[i]);
    }

    return wynik;
}

// dopasowywanie ucznia pod wolny termin
bool Koordynator::dopasuj(int uczenId, const Termin& t) {
    // ucznia nie ma lub ma inne zajecia
    Uczen* u = szkola.znajdzUcznia(uczenId);
    if (u == nullptr) {
        return false;
    }
    Uczen& uczen = *u;
    if (uczen.czyWolny(t) == false) {
        return false;
    }

    // wartosc -1 oznacza, ze jeszcze nikogo nieznaleziono
    int idKorepetytora = -1;

    const vector<Korepetytor>& korepetytorzy = szkola.getKorepetytorzy();
    for (int i = 0; i < korepetytorzy.size(); i++) {
        // wektor TYLKO do odczytu, przez referencje
        const Korepetytor& k = korepetytorzy[i];
        // czy korepetytor ma swoich kompetencjach przedmiot i poziomu ucznia
        // czy nie ma wtedy innej lekcji
        if (k.uczy(uczen.getPotrzeba()) && k.czyWolny(t)) {
            idKorepetytora = k.getId();
            break;
        }
    }

    // zwracamy gdy brak dostepnego nauczyciela
    if (idKorepetytora == -1) {
        return false;
    }

    // wskaznik na korepetytora bez const na właściwego korepetytora z wektora w Szkola, mozna zapisac rezerwacje
    Korepetytor* k = szkola.znajdzKorepetytora(idKorepetytora);
    if (k == nullptr) {
        return false;
    }
    // nie tworzy nowego obiektu, wskazuje wprost na korepetytora
    Korepetytor& korepetytor = *k;

    uczen.zarezerwuj(t);
    korepetytor.zarezerwuj(t);
    uczen.przypisz(idKorepetytora);

    Lekcja nowaLekcja;
    nowaLekcja.uczenId = uczenId;
    nowaLekcja.korepetytorId = idKorepetytora;
    nowaLekcja.termin = t;
    nowaLekcja.typ = uczen.getPotrzeba();
    nowaLekcja.status = StatusLekcji::Zaplanowana;

    uczen.dodajLekcje(nowaLekcja);
    korepetytor.dodajLekcje(nowaLekcja);
    szkola.dodajLekcje(nowaLekcja);
    szkola.usunZOczekujacych(uczenId);

    return true;
}

void Koordynator::zmienStatusLekcji(int uczenId, const Termin& t, StatusLekcji nowyStatus) {
    Lekcja* l = szkola.znajdzLekcje(uczenId, t);
    if (l == nullptr) {
        return;
    }
    Lekcja& lekcja = *l;
    lekcja.status = nowyStatus;

   Uczen* u = szkola.znajdzUcznia(uczenId);
    if (u != nullptr) {
        int przed = u->oplataZaOkres(szkola.getCenaLekcji(), t.tydzien);
        u->ustawStatusLekcji(t, nowyStatus);
        int po = u->oplataZaOkres(szkola.getCenaLekcji(), t.tydzien);

        if (po > przed) {
            u->obciaz(po - przed);
        }
    }

    Korepetytor* k = szkola.znajdzKorepetytora(lekcja.korepetytorId);
    if (k != nullptr) {
        Korepetytor& korepetytor = *k;
        korepetytor.ustawStatusLekcji(t, nowyStatus);
    }
}

// Ksiegowy:
Ksiegowy::Ksiegowy(Szkola& s) : Proces(s) {}

int Ksiegowy::saldo(int okres) const {
    int bilans = 0;
    int stawka = szkola.getCenaLekcji();

    const vector<Uczen>& uczniowie = szkola.getUczniowie();
    for (int i = 0; i < uczniowie.size(); i++) {
        bilans = bilans + uczniowie[i].oplataZaOkres(stawka, okres);
    }

    const vector<Korepetytor>& korepetytorzy = szkola.getKorepetytorzy();
    for (int i = 0; i < korepetytorzy.size(); i++) {
        bilans = bilans + korepetytorzy[i].oplataZaOkres(stawka, okres);
    }

    return bilans;
}

vector<const Uczen*> Ksiegowy::dluznicy() const {
    vector<const Uczen*> wynik;

    const vector<Uczen>& uczniowie = szkola.getUczniowie();
    for (int i = 0; i < uczniowie.size(); i++) {
        if (uczniowie[i].getSaldo() < 0) {
            wynik.push_back(&uczniowie[i]);
        }
    }

    return wynik;
}

void Ksiegowy::zaksiegujWplate(int uczenId, int kwotaGrosze) {
    Uczen* u = szkola.znajdzUcznia(uczenId);
    if (u == nullptr) {
        return;
    }

    Uczen& uczen = *u;
    uczen.wplac(kwotaGrosze);
}