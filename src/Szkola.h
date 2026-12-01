// kontener na dane:
//  - Szkola: uczniowie, korepetytorzy, lekcje, lista oczekujących
//  - operacje dodaj / usuń / szukaj
#pragma once
#include <iostream>
#include <vector>
#include "Osoby.h"
#include "Typy.h"

using namespace std;

class Szkola {
    private:
        vector<Uczen> uczniowie;
        vector<Korepetytor> korepetytorzy;
        vector<Lekcja> lekcje;
        vector<int> oczekujacy; //trzyma ID oczekujacych uczniow
        int cenaLekcjiGrosze;

    public:
        Szkola(int cenaLekcjiGrosze);

        void dodajUcznia(const Uczen& u);
        void dodajKorepetytora(const Korepetytor& k);
        void dodajLekcje(const Lekcja& l);
        void dodajDoOczekujacych(int uczenId);

        void usunUcznia(int id);
        void usunKorepetytora(int id);
        void usunZOczekujacych(int uczenId);

        Uczen* znajdzUcznia(int id); //wskaznik na uczenID
        Korepetytor* znajdzKorepetytora(int id); //wskaznik na korepetytorID
        Lekcja* znajdzLekcje(int uczenId, const Termin& t); //wskaznik na lekcje

        const vector<Uczen>& getUczniowie() const; //dostep do wszystkich uczniow
        const vector<Korepetytor>& getKorepetytorzy() const; //dostep do listy nauczycieli
        const vector<Lekcja>& getLekcje() const; //dostep do statusu lekcji
        const vector<int>& getOczekujacy() const; //dostep do ID uczniow z kolejki oczekujacych
        int getCenaLekcji() const; //cena lekcji
};