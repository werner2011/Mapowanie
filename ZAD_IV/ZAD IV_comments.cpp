#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <chrono>
using namespace std;
// Funkcja do wczytania pliku z instancja
// jako argumenty dostaje nazwe pliku i wektor A
bool Wczytaj(const string &nazwa_pliku, vector<int> &A)
{
	ifstream plik(nazwa_pliku); // otwarcie pliku
	if (!plik)
	{ // jesli nie da sie otworzyc pliku, zwraca false
		return false;
	}
	int x; // liczby calkowite z instancji
	while (plik >> x)
	{					// petla while czyta kolejne liczby calkowite
		A.push_back(x); // kazda czytana liczba calkowita jest dopisana do wektora A
	}
	return true;
}
/* Plik ma zawierac liczby w losowej kolejnosci,a program a odtworzyc z nie go mape
 */
int Znajdz_k(int m)
{ // |A|=m ?
	for (int k = 1; k <= 30; k++)
	{											// petla for dla kolejnych k=1..30
		int oczekiwany = (k + 2) * (k + 1) / 2; // oczekiwany -> to jest moc zbioru A zgodnie ze wzorem
		if (oczekiwany == m)
		{
			return k;
		}
		if (oczekiwany > m)
		{ // przerywa, dalej bedzie wieksze
			break;
		}
	}
	return 0; // nic nie pasuje -> zwraca 0
}
// Funkcja boolowska dla kontroli poprawnosci rozwiazania
/* Argumenty:
 * set<int>&X - aktualnie wstawione punkty (pozycje ciec + konce), na poczatku {0,L}
 * multiset<int>&D - jeszcze nieu�yte odleglosci z multizbioru A
 * vector<int> &usuniete - lista odleglosci, ktore usunelismy z D podczas proby konstrukcji mapy
 */
bool wstaw_punkt(int x, int L, set<int> &X, multiset<int> &D, vector<int> &usuniete)
{
	if (x < 0 || x > L)
	{ // odrzucenie punktu x, gdy x<=0 albo x>=L - nie pozwalam wstawiac koncow jako ciec
		return false;
	}
	if (X.count(x))
	{ // odrzcucenie duplikatu punktu - jesli punkt x istnieje, to nie dodajemy go drugi raz
		return false;
	}
	usuniete.clear(); // wyczyszczenie wektora usuniete
	for (int p : X)
	{											// petla zakresowa po elementach zbioru X dla wstawionego punktu p -> po punktach instniejacych w mapie
		int d = abs(x - p);						// liczy odleglosc d=abs(x-p) mi�dzy nowym punktem x a istniej�cym p, ka�da taka odleg�o�� musi istnie� w multizbiorze odleg�o�ci
		multiset<int>::iterator it = D.find(d); // zwraca iterator do jakiej� kopii d, jesli istnieje, jesli nie to zwraca D.end()
		/* D.find(d) szuka jednej kopii warto�ci d, je�li d wyst�puje kilka razy to iterator wskazuje na jedno wyst�pienie
		 * Je�li d nie wyst�puje to zwraca D.end()
		 */
		// Brakuje odleg�o�ci, wi�c wstawienie punktu jest niemo�liwe
		if (it == D.end())
		{
			for (int r : usuniete)
			{
				/* cofam usuni�te odleg�o�ci - trafiaj� z powrotem do D
				 */
				D.insert(r); // dla usunietej odleglosci r wkladam j� z powrotem do D przez insert
			}
			return false;
		}
		usuniete.push_back(d); // zapamietaj odleglosc
		D.erase(it);		   // usun odleglosc z multizbioru D
	}
	X.insert(x); // dodaj punkt - gdy wszystkie odleglosci istnieja w multizbiorze D
	return true;
}
// Metoda void cofniecie ruchu w przeszukiwaniu z nawrotami (backtracking)
/* Najpierw pr�buje wstawi� punkt x
 * Jesli ga��� nie prowadzi do rozwi�zania to wracam do poprzedniego stanu
 * Metoda dostaje:
 * int x - punkt, kt�ry przed chwil� zosta� dodany do X
 * set<int> &X - aktualny zbior punktow (poloze� ci��)
 * multiset<int> &D - multizbior odleglosci, ktore musimy sprawdzic
 * usuniete - lista odleglosci, ktore podczas wstawiania x zostaly usuniete z D
 */
void Cofnij(int x, set<int> &X, multiset<int> &D, const vector<int> &usuniete)
{
	X.erase(x); // usuwa punkt x ze zbioru X - cofa decyzje o wstawieniu ciecia w pozycji x
	for (int d : usuniete)
	{				 // petla po wektorze usuniete
		D.insert(d); // wstawienie odleglosci z powrotem do D
	}
}
// metoda szukaj - rekurencja
/* int L - dlugosc calego fragmentu DNA
 * int maxind - ile ciec trzeba wstawic (Czyli k)
 * set<int&X - aktualnie wstawione punkty, startowo {0,L}
 * multiset<int> &D - multizbior odleglosci, ktrore sa jeszcze nie u�yte
 * int ind - ile puntow juz wstawiono
 * int *jest - flaga 0=nie znaleziono, 1=znaleziono rozwi�zanie i przerywamy rekurencje
 */
void szukaj(int L, int maxind, set<int> &X, multiset<int> &D, int ind, int *jest)
{
	if (ind == maxind)
	{ // warunek konca rekurencji - mamy komplet punktow (wstawilismy tyle ciec ile trzeba)
		// czy zlu�yli�my wszystkie odleg�o�ci
		if (!D.empty())
		{ // kazda odleglosc z A uzyta raz
			return;
		}
		// Wypisanie mapy
		vector<int> mapa(X.begin(), X.end()); // wektor na mape
		cout << "Mapa: ";					  // mapa to dlugosc odcinkow pomiedzy sasiednimi punktami
		for (int i = 1; i < mapa.size(); i++)
		{
			// wypisanie mapy jako segmenty
			cout << (mapa[i] - mapa[i - 1]);
			// wypisuje spacje, tylko je�li to nie jest ostatni segment
			if (i + 1 < mapa.size())
			{
				cout << " ";
			}
		}
		cout << endl;
		*jest = 1; // ustawienie flagi, �e znaleziono rozwi�zanie
		return;
	}
	else
	{ // gdy rekurencja nie jest zakonczona
		// iterator na najwi�kszy element multizbioru
		// reverrse iterator na najwi�kszy element ostatni w zbiorze (posortowany rosn�co i wiemy, �e ostatni jest najwi�kszy)
		int y = *D.rbegin();		   // rbegin wskazuje na najwi�kszy element w D - czyli najwi�ksz� jeszcze nieu�yt� odleg�o��
		int kandydaci[2] = {L - y, y}; // kandydaci L-y, y
		/* Jesli konce s� w 0 i L to punkt generuj�cy najwi�ksz� pozosta�� odleg�o�� y musi le�e�:
		 * - albo w pozycji y (odleg�o�� y od 0),
		 * - albo w pozycji L-y (odleg�o�� y od L).
		 */
		for (int i = 0; i < 2; i++)
		{ // najpierw probuje cand=L-y potem cand=y
			int cand = kandydaci[i];
			if (i == 1 && kandydaci[0] == kandydaci[1])
			{ // gdy kandydani sa ci sami to drugi raz nie probujemy
				continue;
			}
			// proba wstawienia punktu
			/*
			 * wektor usuniete, gdzie wstawione zostan� odleg�o�ci u�yte
			 */
			vector<int> usuniete;
			if (wstaw_punkt(cand, L, X, D, usuniete))
			{

				// gdy udalo sie wstawic punkt, probuje dolozyc nastepny
				// przejscie o jeden poziom glebiej w drzewie rozwiazan
				szukaj(L, maxind, X, D, ind + 1, jest);
				if (*jest == 1)
				{ // jesli gdzeis znaleziono poprawna mape to nie szukam nastepnej
					return;
				}
				// jesli gala� w drzewie nie dala rozwiazania, cofam ruch
				Cofnij(cand, X, D, usuniete);
			}
		}
	}
}

int main(void)
{
	// Pobranie nazwy pliku od u�ytkownika
	string nazwa_pliku;
	cout << "Podaj nazwe pliku: ";
	cin >> nazwa_pliku;
	vector<int> A; // wektor, do kt�rego wczytam liczby z pliku (multizbior odleglosci)
	if (!Wczytaj(nazwa_pliku, A) || A.empty())
	{ // gdy wczytanie sie nie uda, to koncze program
		cout << "Blad: nie udalo sie wczytac pliku! " << endl;
		return 1;
	}
	// wyznaczenie liczby ciec
	//  A.size() - liczba element�w w multizbiorze
	int k = Znajdz_k(A.size()); // szukanie k zgodnego ze wzorem, gdzie A.size() to moc zbioru
	if (k == 0)
	{ // jesli k nie istnieje, wypisz komunikat
		cout << "Nie istnieje k, zgodne ze wzorem!" << endl;
		return 2;
	}
	auto czas_start = std::chrono::steady_clock::now(); // rozpoczecie pomiaru
	int L = *max_element(A.begin(), A.end());			// wyznaczenie maksmalnej odleglosci
	multiset<int> D;									// multizbior D
	for (int v : A)
	{ // petla for po elementach zbioru A (czyli wczytanego)
		// if (v < 0) { //sprawdzenie czy liczby s� naturalne
		// cout << "Blad - liczby musza byc naturalne! " << endl;
		// return 3;
		//}
		D.insert(v); // wstawienie liczb do multizbioru D
	}
	multiset<int>::iterator itL = D.find(L); // szukanie wartosci L (czyli dlugosci)
	if (itL == D.end())
	{
		cout << "Brak maksymalnej odleglosci w multizbiorze" << endl;
		return 4;
	}
	D.erase(itL);
	set<int> X; // X to zbior punktow
	X.insert(0);
	X.insert(L);
	int max_val = *D.rbegin();
	int pierwszy_punkt = L - max_val; // pierwszy punkt to r�nica mi�dzy d�ugo�ci� a warto�ci� maksymaln�

	// Musimy r�cznie wstawi� ten punkt, aby wystartowa� rekurencj� od poziomu 1
	vector<int> usuniete_start;
	if (!wstaw_punkt(pierwszy_punkt, L, X, D, usuniete_start))
	{
		cout << "Blad: Nie udalo sie wstawic poczatkowego punktu wynikajacego z uproszczenia przeszukiwan." << endl;
		return 5;
	}
	int jest = 0; // flage ustawiamy na nieznaleziono
	szukaj(L, k, X, D, 1, &jest);
	/* Wywolanie rekurencji:
	 * L- dlugosc fragmentu
	 * k - ile punktow wewnetrznych trzeba wstawic
	 * X i D - stan budowania rozwiazania
	 * ind=0 na poczatku nie wstawiono jeszcze zadnego punktu wewnetrznego
	 * &jest -> ustawienie flagi, gdy rekurencja znajdzie rozwi�zanie
	 */
	auto czas_end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>(czas_end - czas_start); // zakonczenie pomiaru
	if (jest == 0)
	{
		cout << "Mapa dla podanego multizbioru nie istnieje! " << endl;
	}
	cout << "Czas: " << duration.count() << " mikrosekund\n";
	return 0;
}