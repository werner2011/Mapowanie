# Rekonstrukcja map restrykcyjnych DNA – Partial Digest Problem

**Język:** [English](README.md) | Polski

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![Bioinformatics](https://img.shields.io/badge/Bioinformatics-228B22?style=for-the-badge)
![Algorithms](https://img.shields.io/badge/Algorithms-purple?style=for-the-badge)
![Backtracking](https://img.shields.io/badge/Backtracking-orange?style=for-the-badge)

## Opis projektu

Implementacja dokładnego algorytmu rekonstrukcji map restrykcyjnych DNA na podstawie multizbioru odległości pomiędzy miejscami restrykcyjnymi.

Algorytm został zaimplementowany w języku C++, natomiast dodatkowy skrypt w języku Python umożliwia generowanie powtarzalnych syntetycznych instancji testowych.

Projekt został opracowany w ramach zajęć z algorytmów kombinatorycznych na Politechnice Poznańskiej.

## Opis problemu kombinatorycznego

Problem częściowego trawienia restrykcyjnego (*Partial Digest Problem*, PDP), jest kombinatorycznym problemem rekonstrukcji położenia punktów na odcinku na podstawie multizbioru wszystkich odległości pomiędzy nimi.

Zakładając, że znamy wszystkie odległości pomiędzy miejscami restrykcyjnymi oraz końcami cząsteczki DNA, celem algorytmu jest odtworzenie położenia tych miejsc.


## Formalizacja matematyczna problemu

Niech dana będzie liniowa cząsteczka DNA o długości L, zawierająca k wewnętrznych miejsc restrykcyjnych.

Poszukiwany zbiór punktów ma postać:

$$
X=\{x_0,x_1,\ldots,x_k,x_{k+1}\}
$$

przy czym:

$$
0=x_0<x_1<\ldots<x_k<x_{k+1}=L
$$

Multizbiór odległości wejściowych definiujemy jako:

$$
A=\lbrace\!\lbrace x_j-x_i : 0\leq i \lt j\leq k+1 \rbrace\!\rbrace
$$

Dla k wewnętrznych miejsc restrykcyjnych liczba wszystkich punktów, uwzględniając oba końce cząsteczki, wynosi:

$$
n=k+2
$$

Liczba odległości pomiędzy wszystkimi nieuporządkowanymi parami punktów wynosi:

$$
m=|A|=\binom{k+2}{2}
=\frac{(k+2)(k+1)}{2}
$$

Na podstawie liczebności multizbioru wejściowego możliwe jest wyznaczenie liczby miejsc restrykcyjnych.

### Przykład

Dla trzech wewnętrznych miejsc restrykcyjnych:

$$
k=3
$$

otrzymujemy pięć punktów:

$$
n=5
$$

oraz dziesięć odległości:

$$
|A|=\binom{5}{2}=10
$$

Przykładowy zbiór pozycji miejsc restrykcyjnych:

$$
X=\{0,2,4,7,10\}
$$


$$
A=\{\!\{2,2,3,3,4,5,6,7,8,10\}\!\}
$$

Wielokrotne wystąpienia identycznych odległości muszą zostać zachowane (multizbiór).

## Zastosowany algorytm

Implementacja wykorzystuje **dokładny algorytm rekurencyjny z nawrotami (backtracking)**, przeszukiwanie w głąb (DFS) oraz odcinanie gałęzi niespełniających warunków problemu.

### 1. Wyznaczenie liczby miejsc restrykcyjnych

Na podstawie liczby elementów multizbioru wejściowego wyznaczana jest liczba miejsc restrykcyjnych k, spełniająca równanie:

$$
|A|=\frac{(k+2)(k+1)}{2}
$$

Za wykonanie tego etapu odpowiada funkcja `Znajdz_k()`.


### 2. Wyznaczenie długości cząsteczki DNA

Największa odległość znajdująca się w multizbiorze odpowiada odległości pomiędzy końcami cząsteczki DNA:

$$
L=\max(A)
$$

Inicjalizowany jest zbiór odtworzonych pozycji:

$$
X=\{0,L\}
$$

Następnie z multizbioru niewykorzystanych odległości D usuwane jest jedno wystąpienie wartości L.

### 3. Redukcja symetrii

Mapa restrykcyjna oraz jej odbicie lustrzane generują identyczny multizbiór odległości.

Jeżeli zbiór pozycji ma postać:

$$
X=\{x_0,x_1,\ldots,x_{k+1}\}
$$

to jego odbicie:

$$
X'=\{L-x:x\in X\}
$$

generuje taki sam multizbiór odległości.

Nie ma więc konieczności niezależnego przeszukiwania obu symetrycznych wariantów.

Pierwszy wewnętrzny punkt umieszczany jest na pozycji:

$$
x_1=L-\max(D)
$$

W kodzie odpowiada temu fragment:

```cpp
int max_val = *D.rbegin();
int pierwszy_punkt = L - max_val;
```

Redukcja symetrii ogranicza przestrzeń przeszukiwania bez utraty możliwości znalezienia rozwiązania, jeżeli poszukujemy jednej poprawnej mapy.

### 4. Wyznaczanie kandydatów

Na każdym poziomie rekurencji wybierana jest największa niewykorzystana odległość:

$$
y=\max(D)
$$

Rozpatrywane są wyłącznie dwie możliwe pozycje kolejnego punktu:

$$
x=L-y
$$

lub:

$$
x=y
$$

W implementacji:

```cpp
int y = *D.rbegin();

int kandydaci[2] = {L - y, y};
```

Właściwość ta pozwala uniknąć sprawdzania wszystkich możliwych pozycji na odcinku DNA.

Jeżeli oba warianty prowadzą do identycznej pozycji, drugi kandydat zostaje pominięty.

### 5. Weryfikacja poprawności kandydata

Dla potencjalnej pozycji x obliczane są wszystkie odległości pomiędzy nowym punktem a punktami znajdującymi się już w zbiorze X:

$$
\Delta(x,X)=\{\!\{|x-p|:p\in X\}\!\}
$$

Po zaakceptowaniu kandydata:
- nowy punkt zostaje dodany do zbioru X,
- odpowiadające mu odległości zostają usunięte z multizbioru D,
- wykonywane jest kolejne wywołanie rekurencyjne.

Za sprawdzanie i dodawanie punktów odpowiada funkcja `wstaw_punkt()`.

### 6. Backtracking – cofanie decyzji

Jeżeli umieszczenie punktu nie prowadzi do poprawnego rozwiązania, algorytm cofa podjętą decyzję.

W tym celu:

- usuwa ostatnio dodany punkt ze zbioru X,
- przywraca wcześniej usunięte odległości do multizbioru D,
- rozpatruje kolejnego kandydata.

Mechanizm został zaimplementowany w funkcji `Cofnij()`:

```cpp
void Cofnij(int x,set<int>& X,multiset<int>& D,const vector<int>& usuniete)
{
    X.erase(x);

    for (int d : usuniete)
    {
        D.insert(d);
    }
}
```

Dzięki zastosowaniu backtrackingu możliwe jest przeszukiwanie różnych konfiguracji miejsc restrykcyjnych bez konieczności kopiowania całego problemu przy każdym wywołaniu rekurencyjnym.

### 7. Warunek zakończenia

Rozwiązanie zostaje znalezione, jeżeli umieszczono wszystkie wymagane punkty i wykorzystano wszystkie odległości:

$$
|X|=k+2
$$

$$
D=\varnothing
$$

Program zwraca długości kolejnych fragmentów cząsteczki:

$$
d_i=x_i-x_{i-1}
$$

Algorytm kończy działanie po znalezieniu pierwszej poprawnej mapy restrykcyjnej.

## Struktury danych

| Struktura danych | Zastosowanie |
|---|---|
| `std::vector<int>` | Przechowywanie danych wejściowych i usuniętych odległości |
| `std::set<int>` | Uporządkowany zbiór odtworzonych pozycji |
| `std::multiset<int>` | Przechowywanie niewykorzystanych odległości z zachowaniem wielokrotności |
| `std::chrono::steady_clock` | Pomiar czasu wykonania algorytmu |

Zastosowanie multizbioru jest szczególnie istotne, ponieważ różne pary miejsc restrykcyjnych mogą być oddalone od siebie o tę samą odległość.

Zwykły zbiór `set<int>` nie pozwalałby na zachowanie tych powtórzeń.

## Implementacja programu

| Funkcja | Zadanie |
|---|---|
| `Wczytaj()` | Wczytywanie multizbioru odległości |
| `Znajdz_k()` | Wyznaczanie liczby miejsc restrykcyjnych |
| `wstaw_punkt()` | Weryfikacja i dodawanie kolejnego punktu |
| `Cofnij()` | Cofanie decyzji oraz przywracanie odległości |
| `szukaj()` | Rekurencyjne przeszukiwanie przestrzeni rozwiązań |
| `main()` | Inicjalizacja algorytmu i pomiar czasu |

## Analiza złożoności obliczeniowej

Niech k oznacza liczbę wewnętrznych miejsc restrykcyjnych.

Liczebność multizbioru wejściowego wynosi:

$$
|A|=\frac{(k+2)(k+1)}{2}
$$

Zatem:

$$
|A|=O(k^2)
$$

### Złożoność czasowa

Na każdym poziomie rekurencji algorytm rozpatruje maksymalnie dwóch kandydatów.

Maksymalna głębokość drzewa przeszukiwania wynosi O(k), natomiast liczba potencjalnych stanów:

$$
O(2^k)
$$

Sprawdzenie pojedynczego kandydata wymaga obliczenia odległości względem wcześniej umieszczonych punktów oraz wykonania operacji na multizbiorze.

Koszt sprawdzenia i aktualizacji struktur danych wynosi:

$$
O(k\log k)
$$

Górne ograniczenie złożoności czasowej całego przeszukiwania:

$$
O(2^k\cdot k\log k)
$$

### Złożoność pamięciowa

Multizbiór odległości zawiera O(k²) elementów. Dodatkowo przechowywane są pozycje punktów oraz informacje potrzebne do cofania decyzji.

Złożoność pamięciowa wynosi:

$$
O(k^2)
$$

### Zestawienie

| Etap algorytmu | Złożoność czasowa |
|---|---|
| Wczytywanie danych | O(k²) |
| Wyznaczenie maksymalnej odległości | O(k²) |
| Konstrukcja multizbioru | O(k² log k) |
| Sprawdzenie pojedynczego kandydata | O(k log k) |
| Przeszukiwanie rekurencyjne | O(2^k · k log k) |

W praktyce redukcja symetrii oraz odcinanie niepoprawnych gałęzi mogą znacząco ograniczyć liczbę analizowanych stanów.

## Struktura repozytorium

```text
Mapowanie/
├── ZAD_IV/
│   ├── ZAD_IV.cpp
│   ├── Instancja_test.txt
│   ├── ZAD IV.vcxproj
│   └── ZAD IV.vcxproj.filters
├── instancje/
│   ├── benchmarks/
│   ├── old_instances/
│   └── wygenerowane/
├── mapy_wzorcowe/
├── Generator_inst.py
├── ZAD IV.sln
├── .gitignore
├── README.md
└── README_PL.md
```

| Katalog lub plik | Zawartość |
|---|---|
| `ZAD_IV/` | Implementacja algorytmu w C++ i pliki projektu Visual Studio |
| `Generator_inst.py` | Generator syntetycznych instancji testowych |
| `instancje/benchmarks/` | Instancje benchmarkowe |
| `instancje/old_instances/` | Archiwalne instancje testowe |
| `instancje/wygenerowane/` | Wygenerowane instancje |
| `mapy_wzorcowe/` | Mapy referencyjne |
| `ZAD IV.sln` | Rozwiązanie Visual Studio |

## Kompilacja i uruchomienie

Program wykorzystuje standardowe biblioteki języka C++ i nie wymaga instalowania dodatkowych bibliotek bioinformatycznych.

### Pobranie repozytorium

```bash
git clone https://github.com/werner2011/Mapowanie.git
cd Mapowanie
```

### Windows – PowerShell i GCC

Kompilacja z głównego katalogu repozytorium:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic "ZAD_IV/ZAD_IV.cpp" -o mapping.exe
```

Uruchomienie:

```powershell
.\mapping.exe
```

### Linux / WSL

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic "ZAD_IV/ZAD_IV.cpp" -o mapping

./mapping
```

### Visual Studio 2022

Program można również kompilować w środowisku Visual Studio 2022 z zainstalowanymi narzędziami programistycznymi C++.

W przypadku zmiany nazw katalogów należy upewnić się, że ścieżki zapisane w plikach `.sln`, `.vcxproj` oraz `.vcxproj.filters` odpowiadają rzeczywistemu położeniu kodu źródłowego.

## Przykład działania programu

### Eksperyment 1 – podstawowa instancja testowa

Plik wejściowy:

```text
2 2 3 3 4 5 6 7 8 10
```

Uruchomienie:

```text
Podaj nazwe pliku: ZAD_IV/Instancja_test.txt
```

Oczekiwany wynik:

```text
Mapa: 2 2 3 3
```

Odtworzone pozycje:

$$
X=\{0,2,4,7,10\}
$$

Schemat mapy restrykcyjnej:

```text
0       2       4           7           10
|---2---|---2---|-----3-----|-----3-----|
```

| Parametr | Wartość |
|---|---:|
| Liczba miejsc restrykcyjnych | 3 |
| Liczba wszystkich punktów | 5 |
| Liczba odległości | 10 |
| Całkowita długość DNA | 10 |
| Liczba fragmentów | 4 |

### Eksperyment 2 – instancja benchmarkowa 11a

Plik wejściowy:

```text
instancje/benchmarks/11a.txt
```

Wynik rzeczywistego uruchomienia programu:

```text
Mapa: 4 6 5 8 3 9 5 2 4 7 8 6
Czas: 7396 mikrosekund
```

Odtworzone pozycje:

$$
X=\{0,4,10,15,23,26,35,40,42,46,53,61,67\}
$$

| Parametr | Wartość |
|---|---:|
| Liczba miejsc restrykcyjnych | 11 |
| Liczba wszystkich punktów | 13 |
| Liczba odległości | 78 |
| Całkowita długość DNA | 67 |
| Liczba fragmentów | 12 |
| Czas pojedynczego uruchomienia | 7,396 ms |

Podany czas pochodzi z pojedynczego uruchomienia programu i zależy od konfiguracji sprzętowej, systemu operacyjnego oraz parametrów kompilacji.

Pomiar obejmuje inicjalizację struktur danych, przeszukiwanie rekurencyjne oraz wypisanie znalezionej mapy. Nie obejmuje wczytywania pliku wejściowego.

## Generator instancji testowych

Skrypt `Generator_inst.py` umożliwia tworzenie syntetycznych map restrykcyjnych oraz generowanie odpowiadających im multizbiorów odległości.

Generator realizuje następujące etapy:

1. Losowanie długości kolejnych fragmentów DNA.
2. Wyznaczanie pozycji miejsc restrykcyjnych.
3. Obliczanie wszystkich odległości pomiędzy parami punktów.
4. Sprawdzanie poprawności liczebności multizbioru.
5. Zapisywanie instancji testowych.
6. Zapisywanie map referencyjnych.

### Uruchomienie generatora

```bash
python Generator_inst.py
```

Skrypt wykorzystuje wyłącznie standardowe biblioteki języka Python.

Domyślne ziarno generatora liczb pseudolosowych:

```python
seed = 2026
```

Zastosowanie stałego ziarna pozwala na powtarzalne generowanie danych przy tej samej wersji środowiska i kodu generatora.

### Parametry generowanych instancji

| Liczba miejsc restrykcyjnych k | Liczba punktów | Liczba odległości | Liczba map |
|---:|---:|---:|---:|
| 5 | 7 | 21 | 2 |
| 8 | 10 | 45 | 2 |
| 11 | 13 | 78 | 2 |
| 14 | 16 | 120 | 2 |

Łącznie generator tworzy:

- 8 syntetycznych map restrykcyjnych,
- 24 pliki wejściowe,
- 8 plików referencyjnych.

Dla każdej mapy zapisywane są trzy warianty kolejności odległości.

| Rozszerzenie | Zawartość |
|---|---|
| `.txt` | Odległości uporządkowane rosnąco |
| `.desc.txt` | Odległości uporządkowane malejąco |
| `.shuf.txt` | Odległości w kolejności losowej |
| `.truth.txt` | Referencyjne długości fragmentów i pozycje punktów |

Wygenerowane pliki zapisywane są w katalogu `instances_pdp/`.

Pliki referencyjne służą do późniejszej weryfikacji wyników i nie stanowią danych wejściowych algorytmu rekonstrukcyjnego.