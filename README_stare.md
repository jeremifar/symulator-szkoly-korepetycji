# Symulator szkoły korepetycji

Projekt zaliczeniowy z programowania obiektowego w C++.

## Cel
Program symuluje pracę szkoły korepetycji: dopasowuje nowych uczniów
do wolnych terminów korepetytorów oraz rozlicza opłaty w wybranym okresie

## Planowane klasy

### Osoby

- **Osoba** - abstrakcyjna klasa bazowa. Przechowuje id, imię, nazwisko oraz kalendarz (macierz: dni tygodnia x godziny). Deklaruje metodę wirtualną 'oplataZaOkres(stawkaZaLekcje, okres)', którą nadpisujuą klasy pochodne.

- **Uczen** - dziedziczy po **Osoba**. Klient szkoły, ma saldo saldo, które rośnie po wpłacie i po każdej lekcji. Zna typ korepetycji, których potrzebuje i korepetytora, do którego jest przypisany prze koordynatora. Jego 'oplataZaOkres' uwzględnia zniżkę dla klienta.

- **Korepetytor** - dziedziczy po **Osoba**. Ma kompetencje (przedmioty oraz poziomy), stawkę oraz listę wolnych terminów. Pilnuje braku kolizji, a w jej przypadku kończy się wyjątkiem (throw i try dla koordynatora). Jego 'oplataZaOkres' uwzględnia premię.

## Procesy zarządzające szkołą:
- **Koordynator** - dziedziczy po **Proces** odpowiada za osoby i grafik: dopasowuje nowych uczniów do pierwszego wolnego terminu lub zwraca brak wolnych terminów. Prowadzi listę oczekujących osób.

- **Ksiegowy** - dziedziczy po **Proces** liczy saldo w okresie 'saldo(okres)', dłużników, wypłaty i bilans szkoły, Nie zajmuje się grafikiem, rozdzielenie od koordynatora wynika z zasady SRP.

### Terminy i lekcje

**Termin**
Dzień, godzina i długość zajęć. Przeciążone operatory `==`, `<`
i `<<` służą do wykrywania kolizji, sortowania i wypisywania.

**Lekcja** (dziedziczy po Termin)
Konkretna lekcja: termin wraz z typem lekcji.

### Kontener

**Szkola**
Przechowuje wszystkie dane (uczniowie, korepetytorzy, lekcje, lista
oczekujących) i udostępnia operacje dodaj / usuń / szukaj / zmień.
Prowadzi symulację miesiąca.

## Przypadki użycia

### 1. Liczenie salda w danym okresie

**Aktor:** Księgowy

**Opis:** Księgowy liczy saldo szkoły za wybrany okres (np. tydzień
albo miesiąc).

**Przebieg:**
1. Wywoływana jest metoda `Ksiegowy::saldo(okres)`.
2. Księgowy pobiera od Koordynatora listę wszystkich osób
   (`Koordynator::wszystkieOsoby`). Koordynator bierze ją ze szkoły.
3. Dla każdej osoby Księgowy wywołuje
   `Osoba::oplataZaOkres(stawkaZaLekcje, okres)`.
   Metoda jest wirtualna i nadpisana w klasach pochodnych:
   - **Uczen** - opłata za lekcje w okresie, pomniejszona o zniżkę
     dla klienta,
   - **Korepetytor** - wynagrodzenie za lekcje w okresie, powiększone
     o premię w danym okresie.
4. Księgowy sumuje wyniki wszystkich osób i zwraca saldo.

**Polimorfizm:** Księgowy wywołuje tę samą metodę na wszystkich osobach,
nie sprawdzając ich typu. Wynik zależy od tego, czy dana osoba jest
uczniem, czy korepetytorem.

### 2. Dodanie nowego ucznia i wyszukanie korepetytora

**Aktor:** Koordynator

**Dane wejściowe:**
- nowy uczeń z własnym terminarzem (kiedy może mieć lekcje)
  i typem korepetycji (przedmiot i poziom).

**Stan szkoły:** szkoła zna wszystkie bieżące terminarze lekcji
oraz wolne terminy korepetytorów.

**Przebieg:**
1. Powstaje obiekt nowego ucznia.
2. Koordynator wybiera korepetytorów uczących danego typu korepetycji.
3. Szuka pierwszego wolnego terminu pasującego jednocześnie
   do terminarza ucznia i do wolnych terminów korepetytora.
4. Rezerwuje znaleziony termin i tworzy lekcję (termin + typ lekcji).
5. Uczeń zostaje dodany do szkoły i przypisany do korepetytora.

**Sytuacje alternatywne:**
- brak korepetytora uczącego danego typu - uczeń trafia na listę
  oczekujących,
- brak wspólnego wolnego terminu - uczeń trafia na listę oczekujących,
- próba zajęcia zajętego terminu - korepetytor zgłasza wyjątek,
  a Koordynator szuka następnego terminu lub następnego korepetytora.

## Relacje między klasami

### Dziedziczenie
- `Uczen` i `Korepetytor` dziedziczą po `Osoba` (uczestnicy szkoły).
- `Koordynator` i `Ksiegowy` dziedziczą po `Proces` (procesy
  zarządzające szkołą).
- `Lekcja` dziedziczy po `Termin`.

### Kompozycja (część nie istnieje bez całości)
- `Szkola` zawiera uczniów, korepetytorów, lekcje i listę oczekujących.
- `Osoba` zawiera swój kalendarz (macierz: dni tygodnia x godziny).
- `Korepetytor` zawiera swoją listę wolnych terminów.

### Powiązanie (stałe odwołanie do innego obiektu)
- `Proces` przechowuje referencję do `Szkola`, na której pracuje.
  Dziedziczą ją `Koordynator` i `Ksiegowy`.
- `Szkola` ma po jednym `Koordynatorze` i `Ksiegowym`.

### Zależność (klasa tylko korzysta z innej w metodzie)
- `Koordynator` korzysta z `Korepetytor` i `Uczen`, żeby dopasować
  termin.
- `Ksiegowy` korzysta z `Koordynator` (pobiera od niego listę
  wszystkich osób) oraz z `Osoba` (wywołuje na każdej
  `oplataZaOkres`).


### Podsumowanie

```
Osoba  <|-- Uczen, Korepetytor
Proces <|-- Koordynator, Ksiegowy
Termin <|-- Lekcja

Szkola      *-- Uczen, Korepetytor, Lekcja
Osoba       *-- kalendarz
Korepetytor *-- wolne terminy
Proces      --> Szkola          (powiązanie)
Szkola      --> Koordynator, Ksiegowy

Koordynator ..> Korepetytor, Uczen   (zależność)
Ksiegowy    ..> Koordynator, Osoba   (zależność)
```
