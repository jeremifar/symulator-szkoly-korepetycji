#include <iostream>
#include <vector>
#include "Typy.h"
#include "Osoby.h"
#include "Szkola.h"
#include "Procesy.h"

using namespace std;

// =========================================================================
// SYMULACJA 1: Wzorowy tydzien pracy szkoly (wszystko idzie zgodnie z planem)
// Pokazuje: CRUD, enkapsulacje, rabat 10%, premie korepetytora i polimorfizm
// =========================================================================
void symulacja1_WzorowyTydzien() {
    cout << "\n======================================================\n";
    cout << " SYMULACJA 1: WZOROWY TYDZIEN PRACY SZKOLY            \n";
    cout << "======================================================\n";

    // 1. Otwarcie szkoly i zatrudnienie kadry
    Szkola szkola(10000); // cena jednej lekcji dla ucznia: 100.00 zl
    Koordynator koordynator(szkola);
    Ksiegowy ksiegowy(szkola);

    Kompetencja matPodst{Przedmiot::Matematyka, Poziom::Podstawowa};
    Kompetencja matRozsz{Przedmiot::Matematyka, Poziom::SredniaRozszerzenie};
    Kompetencja infRozsz{Przedmiot::Informatyka, Poziom::SredniaRozszerzenie};

    Korepetytor k1(1, "Jan", "Kowalski", 6000); // stawka bazowa: 60.00 zl
    k1.dodajKompetencje(matPodst);
    k1.dodajKompetencje(matRozsz);

    // Podwyzka dla Jana po okresie probnym (setter + getter -> enkapsulacja)
    k1.setStawka(6500);
    cout << "[Kadry] Zatrudniono Jana Kowalskiego. Stawka po podwyzce: "
         << k1.getStawka() / 100.0 << " zl\n";

    Korepetytor k2(2, "Anna", "Nowak", 7000); // stawka bazowa: 70.00 zl
    k2.dodajKompetencje(infRozsz);

    szkola.dodajKorepetytora(k1);
    szkola.dodajKorepetytora(k2);

    // 2. Rejestracja uczniow i obsluga rezygnacji (operacje CRUD)
    Uczen u1(101, "Kacper", "Zielinski", matRozsz);
    Uczen u2(102, "Maja", "Wisniewska", infRozsz);
    Uczen u3(103, "Piotr", "Lewandowski", matPodst);

    szkola.dodajUcznia(u1);
    szkola.dodajUcznia(u2);
    szkola.dodajUcznia(u3);
    szkola.dodajDoOczekujacych(101);
    szkola.dodajDoOczekujacych(102);
    szkola.dodajDoOczekujacych(103);

    // Uczen 103 rezygnuje przed startem zajec -> szukamy go i usuwamy ze szkoly
    Uczen* rezygnujacy = szkola.znajdzUcznia(103);
    if (rezygnujacy != nullptr) {
        cout << "[Zapisy] Uczen " << rezygnujacy->getImie() << " " << rezygnujacy->getNazwisko()
             << " (ID 103) zrezygnowal. Usuwanie z bazy...\n";
        szkola.usunUcznia(103);
        szkola.usunZOczekujacych(103);
    }

    // 3. Ukladanie grafiku przez Koordynatora
    // Kacper bierze 4 lekcje matematyki (lapie znizke 10%),
    // a Maja 4 lekcje informatyki (Jan ma 4h, Anna 4h).
    Termin terminyKacpra[4] = {
        // tydzien, dzien tyg, godzina, czas trwania
        {1, 1, 16, 60}, 
        {1, 2, 16, 60}, 
        {1, 3, 16, 60}, 
        {1, 4, 16, 60}
    };
    // dodac stale opisujace int
    Termin terminyMai[4] = {
        {1, 1, 17, 60}, 
        {1, 2, 17, 60}, 
        {1, 3, 17, 60}, 
        {1, 4, 17, 60}
    };

    for (int i = 0; i < 4; i++) {
        koordynator.dopasuj(101, terminyKacpra[i]);
        koordynator.dopasuj(102, terminyMai[i]);
    }
    cout << "[Grafik] Dopasowano zajecia. Liczba uczniow na liscie oczekujacych: "
         << szkola.getOczekujacy().size() << "\n";

    // Wszystkie zaplanowane zajecia sie odbywaja
    for (int i = 0; i < 4; i++) {
        koordynator.zmienStatusLekcji(101, terminyKacpra[i], StatusLekcji::Odbyta);
        koordynator.zmienStatusLekcji(102, terminyMai[i], StatusLekcji::Odbyta);
    }

    // 4. Rozliczenie tygodniowe - POLIMORFIZM (wskazniki Osoba*)
    cout << "\n[Ksiegowosc] Polimorficzne podsumowanie osob (Osoba*):\n";
    // wskaznik na klase bazowa: Osoba
    vector<const Osoba*> wszystkieOsoby = koordynator.wszystkieOsoby();
    int cenaLekcji = szkola.getCenaLekcji();

    for (size_t i = 0; i < wszystkieOsoby.size(); i++) {
        // wywoluje oplataZaOkres na kazdym wskazniku
        int bilansOsoby = wszystkieOsoby[i]->oplataZaOkres(cenaLekcji, 1);
        cout << " - " << wszystkieOsoby[i]->getImie() << " " << wszystkieOsoby[i]->getNazwisko()
             << ": " << bilansOsoby / 100.0 << " zl\n";
    }

    cout << "[Ksiegowosc] Zysk netto szkoly w 1. tygodniu: " << ksiegowy.saldo(1) / 100.0 << " zl\n";

    // 5. Kontrola dluznikow i wplaty od rodzicow
    cout << "[Ksiegowosc] Dluznicy przed zaksiegowaniem przelewow: " << ksiegowy.dluznicy().size() << "\n";
    ksiegowy.zaksiegujWplate(101, 36000); // Kacper oplaca 360 zl (po znizce 10%)
    ksiegowy.zaksiegujWplate(102, 36000); // Maja oplaca 360 zl (po znizce 10%)
    cout << "[Ksiegowosc] Dluznicy po zaksiegowaniu przelewow: " << ksiegowy.dluznicy().size() << "\n";
}

// =========================================================================
// SYMULACJA 2: Trudny tydzien (kolizje, brak kadry, odwolania i operatory)
// Pokazuje: przeciazone operatory (<<, <, ==), brak korepetytora, KolizjaTerminu
// =========================================================================
void symulacja2_TrudnyTydzien() {
    cout << "\n======================================================\n";
    cout << " SYMULACJA 2: TRUDNY TYDZIEN (KOLIZJE I BRAK KADRY)   \n";
    cout << "======================================================\n";

    Szkola szkola(10000);
    Koordynator koordynator(szkola);
    Ksiegowy ksiegowy(szkola);

    Kompetencja matPodst{Przedmiot::Matematyka, Poziom::Podstawowa};
    Kompetencja fizRozsz{Przedmiot::Fizyka, Poziom::SredniaRozszerzenie};

    Korepetytor k1(1, "Jan", "Kowalski", 6500);
    k1.dodajKompetencje(matPodst);
    szkola.dodajKorepetytora(k1);

    Uczen u1(101, "Tomek", "Kaczmarek", matPodst);
    Uczen u2(102, "Ola", "Mazur", fizRozsz); // szuka fizyki, ktorej nikt nie uczy!
    szkola.dodajUcznia(u1);
    szkola.dodajUcznia(u2);
    szkola.dodajDoOczekujacych(101);
    szkola.dodajDoOczekujacych(102);

    // 1. Porownywanie i wypisywanie terminow (przeciazone operatory <<, <, ==)
    Termin t1{2, 1, 15, 60}; // tydz. 2, poniedzialek, 15:00
    Termin t2{2, 4, 18, 60}; // tydz. 2, czwartek, 18:00
    Termin t1_duplikat{2, 1, 15, 60};

    cout << "[Terminarz] Proponowany termin 1: " << t1 << "\n"; // operator <<
    cout << "[Terminarz] Proponowany termin 2: " << t2 << "\n";

    if (t1 < t2) { // operator <
        cout << "[Terminarz] Termin 1 wypada wczesniej niz Termin 2.\n";
    }
    if (t1 == t1_duplikat) { // operator ==
        cout << "[Terminarz] Wykryto identyczny termin w zgloszeniach (operator ==).\n";
    }

    // 2. Proba dopasowania ucznia bez odpowiedniego korepetytora
    // Ola zostaje na liscie oczekujacych
    bool udaloSieFizyka = koordynator.dopasuj(102, t1);
    cout << "\n[Grafik] Dopasowanie Fizyki dla Oli (brak kadry): "
         << (udaloSieFizyka ? "SUKCES" : "BRAK KOREPETYTORA - uczen zostaje na liscie oczekujacych") << "\n";
    cout << "[Grafik] Liczba oczekujacych: " << szkola.getOczekujacy().size() << "\n";

    // 3. Rezerwacja terminu dla Tomka i pozniejsze odwolanie lekcji
    // id ucznia, termin
    // zmieniamy saldo tylko dla lekcji odbytej
    koordynator.dopasuj(101, t1);
    koordynator.dopasuj(101, t2);
    koordynator.zmienStatusLekcji(101, t1, StatusLekcji::Odwolana); // odwolana -> brak oplaty
    koordynator.zmienStatusLekcji(101, t2, StatusLekcji::Odbyta);   // odbyta -> 100 zl
    cout << "[Grafik] Tomek odwolal lekcje w terminie 1, a odbyl w terminie 2.\n";
    cout << "[Ksiegowosc] Saldo Tomka (naliczona tylko 1 odbyta lekcja): "
         << szkola.znajdzUcznia(101)->getSaldo() / 100.0 << " zl\n";

    // 4. Proba recznego wpisania zajec w zajety juz termin -> wyjatek KolizjaTerminu
    cout << "\n[Alarm] Proba recznej rezerwacji zajetego terminu (" << t2 << ") u Jana...\n";
    try {
        Korepetytor* jan = szkola.znajdzKorepetytora(1);
        if (jan != nullptr) {
            jan->zarezerwuj(t2);
        }
    } catch (const KolizjaTerminu&) {
        cout << "[WYJATEK ZLAPANY] KolizjaTerminu: Korepetytor ma juz wtedy lekcje! Zapis zablokowany.\n";
    }
}

// =========================================================================
// SYMULACJA 3: Bledy w administracji i ksiegowosci (walidacja danych)
// Pokazuje: obsluge wyjatku NieprawidlowaKwota w roznych klasach
// =========================================================================
void symulacja3_BledyAdministracji() {
    cout << "\n======================================================\n";
    cout << " SYMULACJA 3: BLEDY ADMINISTRACJI I KSIEGOWOSCI       \n";
    cout << "======================================================\n";

    // Blad 1: Proba otwarcia szkoly z cena lekcji 0 zl
    cout << "1) Operator probuje utworzyc szkole z cena lekcji 0 zl...\n";
    try {
        Szkola blednaSzkola(0);
    } catch (const NieprawidlowaKwota&) {
        cout << "[WYJATEK ZLAPANY] NieprawidlowaKwota: Cena lekcji musi byc wieksza od 0!\n";
    }

    // Poprawna inicjalizacja do dalszych testow
    Szkola szkola(10000);
    Ksiegowy ksiegowy(szkola);
    Kompetencja mat{Przedmiot::Matematyka, Poziom::Podstawowa};
    Korepetytor k1(1, "Jan", "Kowalski", 6000);
    Uczen u1(101, "Kacper", "Zielinski", mat);
    szkola.dodajKorepetytora(k1);
    szkola.dodajUcznia(u1);

    // Blad 2: Proba ustawienia ujemnej stawki korepetytorowi
    cout << "2) Administrator wpisuje korepetytorowi stawke -50 zl...\n";
    try {
        Korepetytor* kor = szkola.znajdzKorepetytora(1);
        if (kor != nullptr) {
            kor->setStawka(-5000);
        }
    } catch (const NieprawidlowaKwota&) {
        cout << "[WYJATEK ZLAPANY] NieprawidlowaKwota: Stawka korepetytora nie moze byc ujemna!\n";
    }

    // Blad 3: Ksiegowy myli znak i wpisuje ujemna wplate od ucznia
    cout << "3) Ksiegowy probuje zaksiegowac przelew na kwote -100 zl...\n";
    try {
        ksiegowy.zaksiegujWplate(101, -10000);
    } catch (const NieprawidlowaKwota&) {
        cout << "[WYJATEK ZLAPANY] NieprawidlowaKwota: Kwota wplaty musi byc dodatnia!\n";
    }

    cout << "\n[System] Wszystkie bledy zostaly bezpiecznie przechwycone. Program dziala dalej.\n";
}

int main() {
    int wybor = -1;

    while (wybor != 0) {
        cout << "\n******************************************************\n";
        cout << "       SYMULATOR SZKOLY KOREPETYCJI - WYBOR TRYBU     \n";
        cout << "******************************************************\n";
        cout << "1. Symulacja 1: Wzorowy tydzien pracy (CRUD, znizki, polimorfizm)\n";
        cout << "2. Symulacja 2: Trudny tydzien (operatory terminow, brak kadry, kolizje)\n";
        cout << "3. Symulacja 3: Bledy administracji (obsluga wyjatkow finansowych)\n";
        cout << "4. Uruchom wszystkie 3 symulacje po kolei\n";
        cout << "0. Wyjscie\n";
        cout << "------------------------------------------------------\n";
        cout << "Wybierz symulacje: ";

        if (!(cin >> wybor)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Blad: wpisz cyfre od 0 do 4.\n";
            continue;
        }
        
        switch (wybor) {
            case 1:
                symulacja1_WzorowyTydzien();
                break;
            case 2:
                symulacja2_TrudnyTydzien();
                break;
            case 3:
                symulacja3_BledyAdministracji();
                break;
            case 4:
                symulacja1_WzorowyTydzien();
                symulacja2_TrudnyTydzien();
                symulacja3_BledyAdministracji();
                break;
            case 0:
                cout << "Zamykanie symulatora...\n";
                break;
            default:
                cout << "Nieprawidlowa opcja. Wybierz 0-4.\n";
                break;
        }
    }
    return 0;
}