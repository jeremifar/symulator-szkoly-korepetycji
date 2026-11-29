#include <iostream>
#include "Typy.h"

using namespace std;

int main(){
    // Kompetencja
    cout << "Sprawdzenie poprawnosci dzialania struktury kompetencje: " << endl;
    Kompetencja k1 {Przedmiot::Matematyka, Poziom::SredniaRozszerzenie}; //operator zasiegu, poniewaz siegamy do enum!
    Kompetencja k2 {Przedmiot::Informatyka, Poziom::SredniaPodstawa};
    Kompetencja k3 {Przedmiot::Matematyka, Poziom::SredniaRozszerzenie};

    cout << "Takie same: " << (k1 == k3) << endl;
    cout << "Rozne: " << (k2 == k1) << endl;

    // Termin:
    cout << "Sprawdzenie poprawnosci dzialania struktury Termin: " << endl;
    Termin t1 {1, 16, 60}; //dzien 1, godz 16, 60min
    Termin t2 {1, 16, 60}; //to samo co t1
    Termin t3 {1, 18, 60}; //ten sam dzien, poniejsza godzina
    Termin t4 {2, 10, 60}; //innny dzien (dzien 2)
    
    // 1. Test operatora ==
    cout << "Ten sam dzien i godzina (t1 == t2): " << (t1 == t2) << endl; 
    cout << "Inna godzina (t1 == t3): " << (t1 == t3) << endl;  

    // 2. Test operatora <
    cout << "Wczesniejsza godzina (t1 < t3): " << (t1 < t3) << endl; 
    cout << "Wczesniejszy dzien (t1 < t4): " << (t1 < t4) << endl;  
    cout << "Pozniejszy dzien (t4 < t1): " << (t4 < t1) << endl;  

    // 3. Test operatora <<
    cout << "Wypisanie terminu: " << t1 << endl;

    // Lekcja:
    cout << "Sprawdzenie poprawnosci dzialania struktury Lekcja: " << endl;
    // Kolejność: uczenId, korepetytorId, termin, tydzien, typ, status
    Lekcja l1 {1, 1, t1, 1, k1, StatusLekcji::Zaplanowana};
    // termin i typ dostają cały obiekt struktury Termin i Kompetencja
    cout << "Lekcja (uczenID: " << l1.uczenId << " , tydzien: " << l1.tydzien << "): " << l1.termin << endl;

    l1.status = StatusLekcji::Odbyta;
    cout << "Czy lekcja odbyta: " << (l1.status == StatusLekcji::Odbyta) << endl;

    // Wyjątki:
    try {
    cout << "Przed rzuceniem KolizjaTerminu" << endl;
    throw KolizjaTerminu();
    cout << "Ten napis sie nie wyswietli" << endl;
    } catch (const KolizjaTerminu&) {
        cout << "Zlapano KolizjaTerminu" << endl;
    }

    try {
        throw NieprawidlowaKwota();
    } catch (const NieprawidlowaKwota&) {
        cout << "Zlapano NieprawidlowaKwota" << endl;
    }

    cout << "Koniec testow - program dziala dalej" << endl;

}

