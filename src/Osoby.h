//  uczestnicy szkoły:
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Typy.h"

using namespace std;

// uczestnicy szkoły:

// Osoba (abstrakcyjna): id, imię, nazwisko, kalendarz, virtual oplataZaOkres()
class Osoba {
    private:
        int id;
        string imie, nazwisko;
        // wektor zajetych terminow (dzien + godzina + dlugosc)
        vector<Termin> zajete;
        // wektor do rozliczen (nr tygodnia + przedmiot + status)
        vector<Lekcja> lekcje;

    protected:
        int liczbaLekcji(int okres) const;

    public:
        Osoba(int id, string imie, string nazwisko);
        virtual ~Osoba() = default;

        int getId() const;
        string getImie() const;
        string getNazwisko() const;

        bool czyWolny(const Termin& t) const;
        // zapisuje termin w wektorze zajete, rzuca wyjatek gdy termin jest zajety
        void zarezerwuj(const Termin& t);
        // dopisuje umowiona lekcje do historii osoby
        void dodajLekcje(const Lekcja& l);
        void ustawStatusLekcji(const Termin& t, int tydzien, StatusLekcji nowyStatus);

        // wyliczanie kwoty w groszach
        virtual int oplataZaOkres(int stawkaZaLekcje, int okres) const = 0;
};

// Uczen: saldo, czego się uczy, wplac(), oplataZaOkres() ze zniżką
class Uczen : public Osoba {
    private:
        int saldoGrosze;
        Kompetencja potrzeba;
        int korepetytorID;
    public:
        Uczen(int id, string imie, string nazwisko, Kompetencja potrzeba);

        int getSaldo() const; //zwraca saldo, dla ksiegowego
        void wplac(int kwotaGrosze); //dodaje wplate w groszach, rzuca blad gdy <= 0
        void obciaz(int kwotaGrosze); //odejmuje cene odbytej lekcji
        Kompetencja getPotrzeba() const; //zwraca swoja dla Koordynatora
        void przypisz(int idKorepetytora); //zapisuje ID dobranego nauczyciela

        // liczy oplate za tydzien (ze znizka od 4 lekcji - 10%)
        int oplataZaOkres(int stawkaZaLekcje, int okres) const override;
};

// Korepetytor: kompetencje, stawka, uczy(), oplataZaOkres() z premią
class Korepetytor : public Osoba {
    private:
        int stawkaGrosze;
        vector<Kompetencja> kompetencje;
    public:
        Korepetytor(int id, string imie, string nazwisko, int stawkaGrosze);

        void dodajKompetencje(const Kompetencja& k); //const na strcut Kompetencja
        bool uczy(const Kompetencja& k) const; //flaga do sprawdzenia, czy korepetytor czegos uczy

        int getStawka() const;
        void setStawka(int nowa);

        int oplataZaOkres(int stawkaZaLekcje, int okres) const override;
};