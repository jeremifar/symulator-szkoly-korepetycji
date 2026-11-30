#include <iostream>
#include <string>
#include <vector>
#include "Osoby.h"

using namespace std;

// Osoba:

Osoba::Osoba(int id, string imie, string nazwisko)
    : id(id), imie(imie), nazwisko(nazwisko) {}

int Osoba::getId() const {
    return id;
}
string Osoba::getImie() const {
    return imie;
}
string Osoba::getNazwisko() const {
    return nazwisko;
}

bool Osoba::czyWolny(const Termin& t) const {
    for (int i = 0; i < int(zajete.size()); i++){
        //wykorzystanie wczesniej napisanej metody z przeciazeniem operatorow
        if (t == zajete[i]){ 
            return false;
        } 
    }
    return true;
}

void Osoba::zarezerwuj(const Termin& t) {
    if (czyWolny(t) == false){
        throw KolizjaTerminu(); //rzucenie wyjątku, w main cpp cofamy się do catch, rzucamy błąd i program wykonuje się dalej
    }
    zajete.push_back(t); //zwiekszenie rozmiaru tablicy o 1, wpisanie wartosci na sam koniec
}

void Osoba::dodajLekcje(const Lekcja& l) {
    lekcje.push_back(l);
}

void Osoba::ustawStatusLekcji(const Termin& t, int tydzien, StatusLekcji nowyStatus) {
    for (int i = 0; i < (int)lekcje.size(); i++) {
        if (lekcje[i].termin == t && lekcje[i].tydzien == tydzien) {
            lekcje[i].status = nowyStatus;
            return;
        }
    }
}

int Osoba::liczbaLekcji(int okres) const {
    int licznik = 0;
    for (int i = 0; i < (int)lekcje.size(); i++) {
        if (lekcje[i].tydzien == okres && lekcje[i].status == StatusLekcji::Odbyta) {
            licznik++;
        }
    }
    return licznik;
}

// Uczen:
Uczen::Uczen(int id, string imie, string nazwisko, Kompetencja potrzeba) 
    : Osoba(id, imie, nazwisko), saldoGrosze(0), potrzeba(potrzeba), korepetytorID(-1) {}

int Uczen::getSaldo() const {
    return saldoGrosze;
}

void Uczen::wplac(int kwotaGrosze){
    if (kwotaGrosze <= 0){
        throw NieprawidlowaKwota();
    }
    saldoGrosze += kwotaGrosze;
}

void Uczen::obciaz(int kwotaGrosze) {
    saldoGrosze -= kwotaGrosze; //gdy jest <0, to uczen jest dluznikiem
}

Kompetencja Uczen::getPotrzeba() const {
    return potrzeba;
}

void Uczen::przypisz(int idKorepetytora){
    korepetytorID = idKorepetytora;
}

int Uczen::oplataZaOkres(int stawkaZaLekcje, int okres) const {
    int ile = liczbaLekcji(okres); //metoda z klasy Osoba
    int kwota = ile * stawkaZaLekcje;

    if (ile >= 4) {
        kwota = (kwota * 90) / 100;
    }
    return kwota;
}

// Korepetytor:
Korepetytor::Korepetytor(int id, string imie, string nazwisko, int stawkaGrosze)
     : Osoba(id, imie, nazwisko), stawkaGrosze(stawkaGrosze) {}

void Korepetytor::dodajKompetencje(const Kompetencja& k){
    kompetencje.push_back(k);
}

bool Korepetytor::uczy(const Kompetencja& k) const{
    for (int i = 0; i < kompetencje.size(); i++){
        if (kompetencje[i] == k){
            return true;
        }
    }
    return false;
}

int Korepetytor::getStawka() const {
    return stawkaGrosze;
}
void Korepetytor::setStawka(int nowa){
    if (nowa <= 0){
        throw NieprawidlowaKwota();
    }
    stawkaGrosze = nowa;
}

int Korepetytor::oplataZaOkres(int stawkaZaLekcje, int okres) const {
    int ile = liczbaLekcji(okres);
    int kwota = ile * stawkaGrosze;
    
    if (ile >= 8){
        kwota += 5000;
    }
    return -kwota; //zwraca koszt szkoly
}
