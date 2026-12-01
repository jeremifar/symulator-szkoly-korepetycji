#include <iostream>
#include <vector>
#include "Szkola.h"

using namespace std;

Szkola::Szkola(int cenaLekcjiGrosze) 
    : cenaLekcjiGrosze(cenaLekcjiGrosze) {
        if (cenaLekcjiGrosze <=0){
            throw NieprawidlowaKwota();
        }
    }

void Szkola::dodajUcznia(const Uczen& u) {
    uczniowie.push_back(u);
}

void Szkola::dodajKorepetytora(const Korepetytor& k) {
    korepetytorzy.push_back(k);
}

void Szkola::dodajLekcje(const Lekcja& l) {
    lekcje.push_back(l);
}

void Szkola::dodajDoOczekujacych(int uczenId) {
    oczekujacy.push_back(uczenId);
}

void Szkola::usunUcznia(int id){
    for (int i = 0; i < uczniowie.size(); i++){
        if (uczniowie[i].getId() == id){
            uczniowie.erase(uczniowie.begin() + i);
            return;
        }
        // uczniowe.begin() to iterator - wskaznik na na 0 indeks
        // .erase() nie moze przyjac liczby calkowitej
    }
}

void Szkola::usunKorepetytora(int id){
    for (int i = 0; i < korepetytorzy.size(); i++){
        if (korepetytorzy[i].getId() == id){
            korepetytorzy.erase(korepetytorzy.begin() + i);
            return;
        }
    }
}

void Szkola::usunZOczekujacych(int uczenId){
    for (int i = 0; i < oczekujacy.size(); i++){
        if (oczekujacy[i] == uczenId){
            oczekujacy.erase(oczekujacy.begin() + i);
            return;
        }
    }
}

Uczen* Szkola::znajdzUcznia(int id) {
    for (int i = 0; i < uczniowie.size(); i++) {
        if (uczniowie[i].getId() == id) {
            return &uczniowie[i];
        }
    }
    return nullptr;
}

Korepetytor* Szkola::znajdzKorepetytora(int id){
    for (int i = 0; i < korepetytorzy.size(); i++) {
        if (korepetytorzy[i].getId() == id) {
            return &korepetytorzy[i];
        }
    }
    return nullptr;
}

Lekcja* Szkola::znajdzLekcje(int uczenId, const Termin& t) {
    for (size_t i = 0; i < lekcje.size(); i++) {
        if (lekcje[i].uczenId == uczenId && lekcje[i].termin == t) {
            return &lekcje[i];
        }
    }
    return nullptr;
}

const vector<Uczen>& Szkola::getUczniowie() const {
    return uczniowie;
}

const vector<Korepetytor>& Szkola::getKorepetytorzy() const {
    return korepetytorzy;
}

const vector<Lekcja>& Szkola::getLekcje() const {
    return lekcje;
}

const vector<int>& Szkola::getOczekujacy() const {
    return oczekujacy;
}

int Szkola::getCenaLekcji() const {
    return cenaLekcjiGrosze;
}