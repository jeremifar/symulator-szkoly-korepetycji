# Symulator Szkoły Korepetycji (C++)

## 1. O czym jest program?
Konsolowy symulator szkoły korepetycji:
* Program obsługuje zapisy uczniów i korepetytorów.
* **Koordynator** automatycznie układa grafik: dopasowuje uczniów pod kątem przedmiotu, poziomu i wolnych terminów, pilnuje braku kolizji oraz aktualizuje statusy zajęć.
* Na koniec okresu (tygodnia) **Księgowy** rozlicza finanse szkoły: nalicza uczniom rabat po 4 lekcjach, korepetytorom premie, a także wskazuje listę dłużników i bilans netto.

## 2. Główne warstwy i relacje
* **Typy (`Typy.h`, `Typy.cpp`)** — fundament programu: wyliczenia `enum class` (`Przedmiot`, `Poziom`, `StatusLekcji`), struktury (`Kompetencja`, `Termin`, `Lekcja`), przeciążone operatory oraz własne wyjątki.
* **Osoby (`Osoby.h`, `Osoby.cpp`)** — hierarchia dziedziczenia: abstrakcyjna klasa bazowa `Osoba` z metodą czysto wirtualną oraz klasy pochodne (`Uczen`, `Korepetytor`).
* **Szkola (`Szkola.h`, `Szkola.cpp`)** — kontener danych przechowujący wektory uczniów, korepetytorów, lekcji i listę oczekujących (wraz z kompletem operacji CRUD — *Create, Read, Update, Delete*).
* **Procesy (`Procesy.h`, `Procesy.cpp`)** — logika warstwy biznesowej z dziedziczeniem: klasa bazowa `Proces` oraz klasy pochodne `Koordynator` (odpowiedzialny za grafik) i `Ksiegowy` (odpowiedzialny za finanse).

## 3. Symulacje w `main.cpp`
* **3.1 Wzorowy tydzień:** standardowa praca szkoły (rezygnujący uczeń, zmiana stawki korepetytora, dopasowanie lekcji z rabatem, rozliczenie przez polimorficzny wektor wskaźników, zaksięgowanie wpłat).
* **3.2 Trudny tydzień:** przeciążenie operatorów (wykrywanie konfliktów), pozostawienie ucznia na liście oczekujących, odwołanie lekcji bez naliczania opłaty, wyjątek `KolizjaTerminu`.
* **3.3 Błędy administracji i księgowości:** próba utworzenia szkoły z ceną `0 zł`, wpisanie ujemnej stawki, zaksięgowanie ujemnej kwoty, rzucanie wyjątków oraz ich obsługa przez `try-catch`.

## 4. `Typy.h` i `Typy.cpp` — fundament projektu
Warstwa bez logiki biznesowej — zawiera wyłącznie struktury danych, operatory oraz typy błędów, z których korzysta reszta programu:
* **Typy wyliczeniowe (`enum class`):** `Przedmiot`, `Poziom`, `StatusLekcji` — kompilator pilnuje, aby używać wyłącznie zdefiniowanych wartości.
* **Struktury danych i konstruktor domyślny:** `Kompetencja`, `Termin`, `Lekcja` — domyślnie posiadają sekcję `public` i korzystają z niejawnego konstruktora domyślnego. Wykorzystują przeciążenie operatorów do porównywania wartości.
* **Przeciążone operatory:**
  * `operator==`: służy do porównywania, czy terminy (lub kompetencje) są sobie równe.
  * `operator<`: służy do sprawdzania kolejności chronologicznej (czy dany termin jest wcześniejszy od drugiego).
* **Przeciążenie strumienia wyjścia (`operator<<`):** umożliwia wygodne wypisanie całej struktury `Termin` (oraz pozostałych typów) bezpośrednio na strumień `cout`.
* **Wyjątki:** klasy na dole pliku:
  * `KolizjaTerminu` — rzucany przy próbie zarezerwowania zajętego już terminu.
  * `NieprawidlowaKwota` — rzucany przy podaniu niedodatniej ceny zajęć, stawki lub wpłaty.

## 5. `Osoby.h` i `Osoby.cpp` — dziedziczenie, abstrakcja, polimorfizm i enkapsulacja
* **Klasa abstrakcyjna `Osoba`:** przechowuje wspólne dane (`id`, `imie`, `nazwisko`), listę zajętych terminów (`zajete`) oraz historię lekcji (`historia`).
* **Metoda czysto wirtualna (`oplataZaOkres(...) = 0`):** każda klasa pochodna musi nadpisać własną wersję tej funkcji; klasa posiada również wirtualny destruktor w celu uniknięcia wycieków pamięci.
* **Metoda `liczbaLekcji`:** znajduje się w sekcji `protected`, dzięki czemu klasy pochodne (`Uczen` i `Korepetytor`) korzystają z niej przy obliczaniu swoich rozliczeń.
* **Dziedziczenie i konstruktory klas pochodnych:** klasy pochodne przekazują podstawowe dane (`id`, `imie`, `nazwisko`) do konstruktora klasy bazowej `Osoba`.
* **Polimorfizm:** nadpisywanie metod z użyciem słowa kluczowego `override` (pilnuje zgodności nagłówka funkcji) pozwala uzyskać różne zachowanie pod wspólnym interfejsem:
  * `Uczen::oplataZaOkres`: liczy przychód dla szkoły z uwzględnieniem zniżki dla ucznia.
  * `Korepetytor::oplataZaOkres`: liczy koszt wypłaty dla szkoły z uwzględnieniem premii dla korepetytora (zwraca wartość ujemną).
* **Enkapsulacja i wyjątki:** pola `saldoGrosze` oraz `stawkaGrosze` znajdują się w sekcji `private`, a dostęp do nich jest możliwy wyłącznie za pomocą getterów i setterów. Kontrolują one poprawność danych i rzucają wyjątki przy nieprawidłowej kwocie lub kolizji terminu.

## 6. `Szkola.h` i `Szkola.cpp` — kontener danych i operacje CRUD
* **Przechowywanie danych i kompozycja:** klasa `Szkola` przechowuje w sekcji `private` wektory: `uczniowie`, `korepetytorzy`, `lekcje` oraz `oczekujacy` (kolejka ID uczniów oczekujących). Szkoła przechowuje gotowe obiekty i jest ich właścicielem. W diagramie UML jest to **kompozycja** (czarny romb) — usunięcie obiektu `Szkola` powoduje usunięcie wszystkich jej zasobów, bez których program nie może działać.
* **Konstruktor z walidacją:** `Szkola(int cenaLekcjiGrosze)` — zapisuje bazową cenę lekcji dla ucznia i sprawdza, czy jest większa od zera. Jeśli nie, rzuca wyjątek `NieprawidlowaKwota()`.
* **Operacje CRUD:**
  * *Dodawanie (Create):* `dodajUcznia`, `dodajKorepetytora`, `dodajLekcje`, `dodajDoOczekujacych` — dopisują nowe elementy na koniec wektora (`push_back`).
  * *Usuwanie (Delete):* `usunUcznia`, `usunKorepetytora`, `usunZOczekujacych` — wyszukują element po ID i usuwają go z odpowiedniego wektora.
  * *Wyszukiwanie i modyfikacja (Read / Update):* `znajdzUcznia`, `znajdzKorepetytora`, `znajdzLekcje` — przeszukują wektor i zwracają wskaźnik na znaleziony element (lub `nullptr`, gdy go nie ma), aby `Koordynator` lub `Ksiegowy` mogli bezpośrednio zmienić stan obiektu.
* **Bezpieczny odczyt danych:** gettery w `Szkola.h` to stałe metody (`const`) zwracające stałe referencje (`const vector<...>&`) — pozwala to uniknąć kosztownego kopiowania całych wektorów i blokuje możliwość ich niepożądanej modyfikacji z zewnątrz.

## 7. `Procesy.h` i `Procesy.cpp` — logika biznesowa (`Koordynator` i `Ksiegowy`)
Warstwa ta realizuje hierarchię dziedziczenia, agregację, zasadę pojedynczej odpowiedzialności (SRP), dopasowywanie lekcji oraz rozliczanie finansów:
* **Klasa `Proces`:** przechowuje w sekcji `protected` referencję do obiektu `Szkola`, przekazywaną w konstruktorze. Dziedziczą po niej klasy pochodne: `Koordynator` (odpowiedzialny za grafik) oraz `Ksiegowy` (odpowiedzialny za finanse). Klasa posiada wirtualny destruktor w celu uniknięcia wycieków pamięci.
* **Agregacja:** `Proces` odwołuje się przez referencję do **istniejącego już** obiektu `Szkola` i nie jest jego właścicielem — jest z nim jedynie powiązany. Usunięcie procesu (np. `Koordynatora`) nie usuwa obiektu `Szkola` (pusty romb w UML).
* **`Koordynator::wszystkieOsoby()`:** zbiera adresy wszystkich osób do jednego wektora `wynik` (`vector<const Osoba*>`), co umożliwia polimorficzne wywoływanie `oplataZaOkres`. Wrzucenie uczniów i korepetytorów do wspólnego wektora jest możliwe dzięki temu, że przechowuje on wskaźniki na klasę bazową.
* **`Koordynator::dopasuj(int uczenId, const Termin& t)`:** zwraca `true`, jeśli udało się umówić zajęcia, lub `false` w przeciwnym razie:
  1. Szuka ucznia po ID; gdy ucznia nie ma (`nullptr`) lub ma już inne zajęcia (`uczen.czyWolny(t) == false`), przerywa i zwraca `false`.
  2. Sprawdza, czy któryś korepetytor uczy danego przedmiotu i poziomu oraz ma wolny termin; jeśli brak takiego nauczyciela (`idKorepetytora == -1`), uczeń zostaje na liście oczekujących.
  3. Rezerwuje terminy u obu osób (z zabezpieczeniem w postaci wyjątku `KolizjaTerminu`).
  4. Tworzy obiekt `Lekcja` (uruchamia się niejawny konstruktor domyślny), ustawia status na `Zaplanowana`, zapisuje lekcję u ucznia, u korepetytora oraz w głównej bazie szkoły, a następnie usuwa ucznia z kolejki oczekujących.
* **`Koordynator::zmienStatusLekcji`:** zmienia status lekcji z `Zaplanowana` na `Odbyta` lub `Odwolana` i aktualizuje go również w historii ucznia oraz korepetytora. Przy zmianie statusu sprawdza różnicę w tygodniowej opłacie ucznia (`u->oplataZaOkres` z uwzględnieniem zniżki) przed i po zmianie statusu, obciążając jego saldo odpowiednią kwotą.
* **`Ksiegowy`:**
  * `saldo(int okres)`: pobiera cenę lekcji ze szkoły, zlicza w pętli przychód od uczniów (przez getter `getUczniowie()`), a następnie przechodzi pętlą po korepetytorach (odejmując ich wypłaty) i zwraca gotowy wynik bilansu netto.
  * `dluznicy()`: wyszukuje uczniów, którzy mają nieopłacone lekcje (`getSaldo() < 0`).
  * `zaksiegujWplate()`: przyjmuje przelew od ucznia i aktualizuje jego saldo.

## 8. Scenariusze w `main.cpp`
* **8.1 Wzorowy tydzień pracy:**
  Pokazuje normalne funkcjonowanie szkoły od otwarcia do rozliczenia tygodnia oraz poprawne działanie podstawowych mechanizmów: CRUD, enkapsulacji (podwyżka stawki przez setter), automatycznego naliczania rabatu 10% oraz polimorfizmu przy wspólnym rozliczaniu uczniów i korepetytorów przez wskaźnik:
  * Zatrudnienie Jana Kowalskiego i zmiana jego stawki godzinowej.
  * Dodanie uczniów; Piotr rezygnuje i zostaje usunięty z listy uczniów oraz z kolejki oczekujących.
  * Uczniowie dostają po 4 lekcje w 1. tygodniu, a po zmianie statusu na `Odbyta` otrzymują 10% zniżki.
  * Pobranie wspólnego wektora `wszystkieOsoby` i wywołanie metody `oplataZaOkres` na podstawie wskaźników `Osoba*`.
  * Rozliczenie tygodnia i zaksięgowanie wpłat przez księgowego.
* **8.2 Trudny tydzień:**
  Pokazuje, jak system radzi sobie z nietypowymi sytuacjami — prezentuje w praktyce przeciążone operatory na terminach, bezpieczne pozostawienie ucznia na liście oczekujących przy braku nauczyciela, anulowanie opłaty za odwołaną lekcję oraz przechwycenie wyjątku `KolizjaTerminu` przy próbie podwójnej rezerwacji tego samego terminu:
  * Wypisanie kompetencji, korepetytorów, uczniów oraz ich potrzeb.
  * Wypisanie terminów i ich porównanie za pomocą przeciążonych operatorów (`<<`, `<`, `==`), w tym wykrycie duplikatu.
  * Próba dopasowania Oli do korepetytora bez odpowiednich kompetencji — Ola zostaje na liście oczekujących.
  * Tomek rezerwuje 2 lekcje, jedną odwołuje — jego saldo zmienia się wyłącznie dla lekcji odbytej.
  * Próba ręcznej rezerwacji zajętego już terminu i wymuszenie wyjątku `KolizjaTerminu`.
* **8.3 Błędy administracji i księgowości:**
  * Próba utworzenia szkoły z ceną lekcji `0 zł` kończy się wyjątkiem `NieprawidlowaKwota`.
  * Próba ustawienia ujemnej stawki korepetytora rzuca wyjątek `NieprawidlowaKwota`.
  * Księgowy myli znak i wpisuje ujemną wpłatę — system rzuca wyjątek `NieprawidlowaKwota`.

## 9. FAQ (Najczęściej zadawane pytania)

**1. Co się stanie, gdy podamy niedodatnią kwotę (zero lub liczbę ujemną)?**
System natychmiast zablokuje operację i rzuci własny wyjątek `NieprawidlowaKwota`. Walidacja działa w trzech miejscach: przy tworzeniu szkoły (`Szkola(cena)`), przy zmianie stawki korepetytora (`setStawka`) oraz przy księgowaniu wpłaty ucznia (`Uczen::wplac`). Dzięki temu w programie nie mogą powstać ujemne ceny ani fałszywe wpłaty.

**2. Co się stanie, jeśli spróbujemy zarezerwować ten sam termin drugi raz?**
Metoda `Osoba::zarezerwuj(t)` sprawdza najpierw dostępność za pomocą `czyWolny(t)`, która porównuje terminy przeciążonym operatorem `==`. Gdy wykryje identyczny termin w wektorze `zajete`, przerywa zapis i rzuca wyjątek `KolizjaTerminu`, dzięki czemu grafik danej osoby pozostaje nienaruszony.

**3. Kiedy przysługuje zniżka dla ucznia, a kiedy premia dla korepetytora?**
* **Uczeń** otrzymuje **10% zniżki** na wszystkie zajęcia w danym tygodniu, jeżeli odbędzie w tym okresie co najmniej **4 lekcje** (`liczbaLekcji >= 4`, liczone są wyłącznie lekcje ze statusem `Odbyta`).
* **Korepetytor** otrzymuje jednorazową **premię w wysokości 20 zł** (`2000` groszy) do tygodniowej wypłaty, jeżeli przeprowadzi w danym tygodniu co najmniej **4 lekcje** (`liczbaLekcji >= 4`).

**4. Jak dobiera się uczniów oczekujących do korepetytorów?**
W funkcji `main.cpp` kolejka oczekujących (`szkola.getOczekujacy()`) jest przeglądaną od początku i dla kolejnych ID wywoływana jest metoda `koordynator.dopasuj(uczenId, termin)`. Koordynator sprawdza, czy uczeń jest wolny w danym terminie, a następnie szuka pierwszego korepetytora, który spełnia jednocześnie dwa warunki: uczy wymaganego przedmiotu i poziomu (`k.uczy(potrzeba)`) oraz ma wolny termin (`k.czyWolny(t)`).

**5. Jak wyglądają rozliczenia finansowe w programie?**
Wszystkie kwoty są przechowywane jako liczby całkowite (`int`) w **groszach**, aby uniknąć błędów zaokrągleń typowych dla zmiennoprzecinkowych typów `double`/`float`. Dopiero przy wyświetlaniu na ekranie wartości są dzielone przez `100.0`. Przychody od uczniów mają znak dodatni, natomiast wypłaty dla korepetytorów są zwracane ze znakiem ujemnym, co pozwala księgowemu zsumować obie grupy jedną pętlą w metodzie `saldo(okres)`.

**6. Jak odbywa się dodawanie ucznia, korepetytora oraz lekcji?**
Klasa `Szkola` udostępnia dedykowane metody `dodajUcznia`, `dodajKorepetytora`, `dodajLekcje` oraz `dodajDoOczekujacych`, które dopisują przekazany obiekt na koniec odpowiedniego wektora za pomocą `push_back`. Przy dopasowywaniu lekcji koordynator zapisuje obiekt `Lekcja` równolegle w trzech miejscach: w historii ucznia, w historii korepetytora oraz w głównej bazie szkoły.

**7. Jak odbywa się usuwanie ucznia, korepetytora oraz usuwanie z listy oczekujących?**
Metody `usunUcznia`, `usunKorepetytora` oraz `usunZOczekujacych` w klasie `Szkola` przeszukują odpowiedni wektor pętlą w poszukiwaniu zgodnego ID. Po znalezieniu elementu usuwają go z wektora za pomocą metody `erase(wektor.begin() + i)` i kończą działanie.

**8. Co się dzieje, gdy metoda wyszukująca zwróci `nullptr`?**
Funkcje `znajdzUcznia`, `znajdzKorepetytora` oraz `znajdzLekcje` zwracają `nullptr`, gdy nie znajdą w bazie obiektu o podanym ID lub terminie. W warstwie logiki (`Koordynator` i `Ksiegowy`) każdy wynik wyszukiwania jest natychmiast sprawdzany warunkiem `if (wskaznik == nullptr)` — dzięki temu program bezpiecznie przerywa daną operację (np. zwraca `false`) i nigdy nie dochodzi do błędu naruszenia ochrony pamięci.

**9. Co się dzieje, gdy funkcja `dopasuj` w `Koordynatorze` zwróci `false`?**
Oznacza to, że lekcji nie udało się umówić (z powodu braku ucznia o takim ID, zajętego terminu ucznia albo braku wolnego korepetytora z wymaganymi kompetencjami). W takiej sytuacji nie są dokonywane żadne rezerwacje, nie powstaje obiekt `Lekcja`, a **uczeń pozostaje na liście oczekujących**, aby można było spróbować dopasować go w innym terminie.

**10. Gdzie w projekcie użyto wyjątków?**
* **Definicje klas wyjątków (`Typy.h`):** `KolizjaTerminu` oraz `NieprawidlowaKwota`.
* **Rzucanie wyjątków (`throw`):**
  * `Osoba::zarezerwuj` (`Osoby.cpp`) — rzuca `KolizjaTerminu` przy próbie rezerwacji zajętego terminu.
  * `Uczen::wplac` (`Osoby.cpp`) — rzuca `NieprawidlowaKwota` przy wpłacie $\le 0$.
  * `Korepetytor::setStawka` (`Osoby.cpp`) — rzuca `NieprawidlowaKwota` przy stawce $\le 0$.
  * `Szkola::Szkola` (`Szkola.cpp`) — rzuca `NieprawidlowaKwota` przy cenie lekcji $\le 0$.
* **Przechwytywanie wyjątków (`try / catch`):** w `main.cpp` podczas demonstracji scenariuszy błędów (Symulacja 2 oraz Symulacja 3).