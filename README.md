# Symulator szkoły korepetycji

Projekt zaliczeniowy z programowania obiektowego w języku C++ (standard C++17).

## 1. O czym jest program

Aplikacja konsolowa symulująca zarządzanie szkołą korepetycji. Program przechowuje bazę uczniów i korepetytorów, kontroluje ich dostępność czasową, automatycznie dopasowuje zajęcia na podstawie przedmiotu oraz poziomu edukacji, a także prowadzi rozliczenia finansowe szkoły (naliczając rabaty dla uczniów, premie dla nauczycieli, sprawdzając dłużników oraz księgując wpłaty).

## 2. Architektura projektu i struktura plików

Projekt został podzielony na niezależne warstwy logiczne z rozdzieleniem na pliki nagłówkowe (`.h`) i implementacyjne (`.cpp`):

* `src/Typy.h`, `src/Typy.cpp` — fundament danych: typy wyliczeniowe (`enum class`: `Przedmiot`, `Poziom`, `StatusLekcji`), struktury (`Termin`, `Kompetencja`, `Lekcja`), przeciążone operatory (`==`, `<`, `<<`) oraz własne klasy wyjątków (`KolizjaTerminu`, `NieprawidlowaKwota`).
* `src/Osoby.h`, `src/Osoby.cpp` — hierarchia uczestników szkoły: abstrakcyjna klasa bazowa `Osoba` oraz klasy pochodne `Uczen` i `Korepetytor` wykorzystujące dziedziczenie, metody wirtualne i enkapsulację.
* `src/Szkola.h`, `src/Szkola.cpp` — kontener danych przechowujący wektory uczniów, korepetytorów, lekcji oraz kolejkę oczekujących wraz z kompletem operacji CRUD (dodawanie, wyszukiwanie, usuwanie).
* `src/Procesy.h`, `src/Procesy.cpp` — logika biznesowa podzielona zgodnie z zasadą pojedynczej odpowiedzialności (SRP): klasa bazowa `Proces` oraz wyspecjalizowane klasy `Koordynator` (grafik i dopasowania) i `Ksiegowy` (finanse, saldo i dłużnicy).
* `src/main.cpp` — interaktywne menu konsolowe prezentujące działanie programu w trzech scenariuszach symulacyjnych.
* `run.bat` — skrypt automatyzujący kompilację i uruchomienie programu w systemie Windows.

## 3. Główne klasy, procesy i relacje

### Hierarchia osób (`Osoby`)
* **`Osoba`** *(klasa abstrakcyjna)* — przechowuje `id`, `imie`, `nazwisko`, listę zajętych terminów (`zajete`) oraz historię lekcji (`lekcje`). Deklaruje czysto wirtualną metodę `oplataZaOkres(int stawkaZaLekcje, int okres) const = 0`.
* **`Uczen`** *(dziedziczy po `Osoba`)* — posiada prywatne saldo (`saldoGrosze`), wymaganą kompetencję oraz ID przypisanego korepetytora. Nadpisuje `oplataZaOkres` — przy odbyciu minimum 4 lekcji w tygodniu nalicza **10% zniżki**.
* **`Korepetytor`** *(dziedziczy po `Osoba`)* — posiada stawkę godzinową (`stawkaGrosze`) oraz listę posiadanych kompetencji. Nadpisuje `oplataZaOkres` — wylicza koszt wypłaty dla szkoły, a przy minimum 8 lekcjach w tygodniu dolicza **+50 zł premii**.

### Zarządzanie szkołą (`Szkola` i `Procesy`)
* **`Szkola`** — zarządza obiektami poprzez kompozycję (przechowuje obiekty w wektorach) i udostępnia bezpieczny interfejs do ich dodawania, wyszukiwania (zwracając wskaźnik lub `nullptr`) oraz usuwania.
* **`Proces`** — klasa bazowa przechowująca chronioną referencję `Szkola&` (agregacja).
* **`Koordynator`** *(dziedziczy po `Proces`)* — odpowiada za układanie grafiku (`dopasuj` sprawdza kompetencje nauczyciela oraz dostępność terminu u obu stron), zmianę statusów zajęć (`Odbyta`, `Odwolana`) oraz udostępnianie wspólnej listy wskaźników `vector<const Osoba*>` na potrzeby rozliczeń polimorficznych.
* **`Ksiegowy`** *(dziedziczy po `Proces`)* — oblicza bilans finansowy szkoły za dany tydzień (`saldo(okres)`), wyszukuje uczniów z ujemnym saldem (`dluznicy()`) oraz rejestruje wpłaty (`zaksiegujWplate`).

### Diagram klas UML

```mermaid
classDiagram
    direction TB

    class Przedmiot {
        <<enumeration>>
        Matematyka
        Informatyka
        Fizyka
    }

    class Poziom {
        <<enumeration>>
        Podstawowa
        SredniaPodstawa
        SredniaRozszerzenie
    }

    class StatusLekcji {
        <<enumeration>>
        Zaplanowana
        Odbyta
        Odwolana
    }

    class Kompetencja {
        <<struct>>
        +Przedmiot przedmiot
        +Poziom poziom
        +operator==(inny: Kompetencja) bool
    }

    class Termin {
        <<struct>>
        +int tydzien
        +int dzien
        +int godzina
        +int dlugosc
        +operator==(inny: Termin) bool
        +operator<(inny: Termin) bool
    }

    class Lekcja {
        <<struct>>
        +int uczenId
        +int korepetytorId
        +Termin termin
        +Kompetencja typ
        +StatusLekcji status
    }

    class KolizjaTerminu {
        <<exception>>
    }

    class NieprawidlowaKwota {
        <<exception>>
    }

    class Osoba {
        <<abstract>>
        -int id
        -string imie
        -string nazwisko
        -vector~Termin~ zajete
        -vector~Lekcja~ lekcje
        #liczbaLekcji(okres: int) int
        +Osoba(id: int, imie: string, nazwisko: string)
        +getId() int
        +getImie() string
        +getNazwisko() string
        +czyWolny(t: Termin) bool
        +zarezerwuj(t: Termin) void
        +zwolnij(t: Termin) void
        +dodajLekcje(l: Lekcja) void
        +ustawStatusLekcji(t: Termin, nowyStatus: StatusLekcji) void
        +oplataZaOkres(stawkaZaLekcje: int, okres: int)* int
    }

    class Uczen {
        -int saldoGrosze
        -Kompetencja potrzeba
        -int korepetytorID
        +Uczen(id: int, imie: string, nazwisko: string, potrzeba: Kompetencja)
        +getSaldo() int
        +wplac(kwotaGrosze: int) void
        +obciaz(kwotaGrosze: int) void
        +getPotrzeba() Kompetencja
        +przypisz(idKorepetytora: int) void
        +oplataZaOkres(stawkaZaLekcje: int, okres: int) int
    }

    class Korepetytor {
        -int stawkaGrosze
        -vector~Kompetencja~ kompetencje
        +Korepetytor(id: int, imie: string, nazwisko: string, stawkaGrosze: int)
        +dodajKompetencje(k: Kompetencja) void
        +uczy(k: Kompetencja) bool
        +getStawka() int
        +setStawka(nowa: int) void
        +oplataZaOkres(stawkaZaLekcje: int, okres: int) int
    }

    class Szkola {
        -vector~Uczen~ uczniowie
        -vector~Korepetytor~ korepetytorzy
        -vector~Lekcja~ lekcje
        -vector~int~ oczekujacy
        -int cenaLekcjiGrosze
        +Szkola(cenaLekcjiGrosze: int)
        +dodajUcznia(u: Uczen) void
        +dodajKorepetytora(k: Korepetytor) void
        +dodajLekcje(l: Lekcja) void
        +dodajDoOczekujacych(uczenId: int) void
        +usunUcznia(id: int) void
        +usunKorepetytora(id: int) void
        +usunZOczekujacych(uczenId: int) void
        +znajdzUcznia(id: int) Uczen*
        +znajdzKorepetytora(id: int) Korepetytor*
        +znajdzLekcje(uczenId: int, t: Termin) Lekcja*
        +getUczniowie() vector~Uczen~
        +getKorepetytorzy() vector~Korepetytor~
        +getLekcje() vector~Lekcja~
        +getOczekujacy() vector~int~
        +getCenaLekcji() int
    }

    class Proces {
        #Szkola& szkola
        +Proces(s: Szkola&)
    }

    class Koordynator {
        +Koordynator(s: Szkola&)
        +wszystkieOsoby() vector~const Osoba*~
        +dopasuj(uczenId: int, t: Termin) bool
        +zmienStatusLekcji(uczenId: int, t: Termin, nowyStatus: StatusLekcji) void
    }

    class Ksiegowy {
        +Ksiegowy(s: Szkola&)
        +saldo(okres: int) int
        +dluznicy() vector~const Uczen*~
        +zaksiegujWplate(uczenId: int, kwotaGrosze: int) void
    }

    Osoba <|-- Uczen
    Osoba <|-- Korepetytor
    Proces <|-- Koordynator
    Proces <|-- Ksiegowy

    Szkola *-- Uczen
    Szkola *-- Korepetytor
    Szkola *-- Lekcja
    Osoba *-- Termin
    Osoba *-- Lekcja
    Uczen *-- Kompetencja
    Korepetytor *-- Kompetencja
    Lekcja *-- Termin
    Lekcja *-- Kompetencja

    Proces o-- Szkola
```

## 4. Realizowane scenariusze w programie (`main.cpp`)

Program udostępnia menu oparte na instrukcji `switch`, pozwalające uruchomić niezależne symulacje pracy szkoły:

1. **Symulacja 1 — Wzorowy tydzień pracy szkoły:**
   * Rejestracja korepetytorów i modyfikacja stawki (`setStawka` — enkapsulacja).
   * Dodanie uczniów, wyszukanie i usunięcie rezygnującego ucznia z bazy oraz kolejki oczekujących (CRUD).
   * Dopasowanie po 4 lekcje w tygodniu (automatyczne naliczenie 10% rabatu dla uczniów).
   * Polimorficzne rozliczenie osób przez wektor wskaźników `Osoba*`, wyliczenie zysku szkoły oraz uregulowanie sald dłużników.
2. **Symulacja 2 — Trudny tydzień (kolizje, brak kadry i odwołania):**
   * Prezentacja przeciążonych operatorów `<<`, `<` oraz `==` przy analizie terminów.
   * Próba dopasowania ucznia z Fizyki przy braku odpowiedniego korepetytora (uczeń pozostaje na liście oczekujących).
   * Odwołanie zaplanowanej lekcji (`StatusLekcji::Odwolana`) bez naliczania opłaty.
   * Próba podwójnej rezerwacji zajętego terminu zakończona przechwyceniem wyjątku `KolizjaTerminu`.
3. **Symulacja 3 — Błędy administracji i księgowości:**
   * Walidacja danych wejściowych w konstruktorach i metodach modyfikujących — przechwytywanie wyjątków `NieprawidlowaKwota` w blokach `try / catch` przy próbie ustawienia zerowej ceny lekcji, ujemnej stawki korepetytora oraz ujemnej wpłaty od ucznia.

## 5. Kompilacja i uruchomienie

### Sposób 1: Automatyczny skrypt (Windows)
Uruchom plik **`run.bat`** znajdujący się w głównym folderze repozytorium. Skrypt automatycznie skompiluje wszystkie pliki źródłowe i uruchomi program.

### Sposób 2: Kompilacja ręczna w terminalu (`g++`)
```bash
cd src
g++ -std=c++17 main.cpp Typy.cpp Osoby.cpp Szkola.cpp Procesy.cpp -o program.exe
./program.exe
```

## 6. Przykładowy wynik działania programu

```text
******************************************************
       SYMULATOR SZKOLY KOREPETYCJI - WYBOR TRYBU     
******************************************************
1. Symulacja 1: Wzorowy tydzien pracy (CRUD, znizki, polimorfizm)
2. Symulacja 2: Trudny tydzien (operatory terminow, brak kadry, kolizje)
3. Symulacja 3: Bledy administracji (obsluga wyjatkow finansowych)
4. Uruchom wszystkie 3 symulacje po kolei
0. Wyjscie
------------------------------------------------------
Wybierz symulacje: 1

======================================================
 SYMULACJA 1: WZOROWY TYDZIEN PRACY SZKOLY            
======================================================
[Kadry] Zatrudniono Jana Kowalskiego. Stawka po podwyzce: 65 zl
[Zapisy] Uczen Piotr Lewandowski (ID 103) zrezygnowal. Usuwanie z bazy...
[Grafik] Dopasowano zajecia. Liczba uczniow na liscie oczekujacych: 0

[Ksiegowosc] Polimorficzne podsumowanie osob (Osoba*):
 - Kacper Zielinski: 360 zl
 - Maja Wisniewska: 360 zl
 - Jan Kowalski: -260 zl
 - Anna Nowak: -280 zl
[Ksiegowosc] Zysk netto szkoly w 1. tygodniu: 180 zl
[Ksiegowosc] Dluznicy przed zaksiegowaniem przelewow: 2
[Ksiegowosc] Dluznicy po zaksiegowaniu przelewow: 0
```