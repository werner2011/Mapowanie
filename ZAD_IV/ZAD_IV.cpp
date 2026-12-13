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

bool Wczytaj(const string &nazwa_pliku, vector<int> &A)
{
    ifstream plik(nazwa_pliku);
    if (!plik)
    {
        return false;
    }
    int x;
    while (plik >> x)
    {
        A.push_back(x);
    }
    return true;
}

int Znajdz_k(int m)
{
    for (int k = 1; k <= 30; k++)
    {
        int oczekiwany = (k + 2) * (k + 1) / 2;
        if (oczekiwany == m)
        {
            return k;
        }
        if (oczekiwany > m)
        {
            break;
        }
    }
    return 0;
}

bool wstaw_punkt(int x, int L, set<int> &X, multiset<int> &D, vector<int> &usuniete)
{
    if (x < 0 || x > L)
    {
        return false;
    }
    if (X.count(x))
    {
        return false;
    }
    usuniete.clear();
    for (int p : X)
    {
        int d = abs(x - p);
        multiset<int>::iterator it = D.find(d);
        if (it == D.end())
        {
            for (int r : usuniete)
            {
                D.insert(r);
            }
            return false;
        }
        usuniete.push_back(d);
        D.erase(it);
    }
    X.insert(x);
    return true;
}

void Cofnij(int x, set<int> &X, multiset<int> &D, const vector<int> &usuniete)
{
    X.erase(x);
    for (int d : usuniete)
    {
        D.insert(d);
    }
}

void szukaj(int L, int maxind, set<int> &X, multiset<int> &D, int ind, int *jest)
{
    if (ind == maxind)
    {
        if (!D.empty())
        {
            return;
        }
        vector<int> mapa(X.begin(), X.end());
        cout << "Mapa: ";
        for (int i = 1; i < mapa.size(); i++)
        {
            cout << (mapa[i] - mapa[i - 1]);
            if (i + 1 < mapa.size())
            {
                cout << " ";
            }
        }
        cout << endl;
        *jest = 1;
        return;
    }
    else
    {
        int y = *D.rbegin();
        int kandydaci[2] = {L - y, y};

        for (int i = 0; i < 2; i++)
        {
            int cand = kandydaci[i];
            if (i == 1 && kandydaci[0] == kandydaci[1])
            {
                continue;
            }
            vector<int> usuniete;
            if (wstaw_punkt(cand, L, X, D, usuniete))
            {
                szukaj(L, maxind, X, D, ind + 1, jest);
                if (*jest == 1)
                {
                    return;
                }
                Cofnij(cand, X, D, usuniete);
            }
        }
    }
}

int main(void)
{
    string nazwa_pliku;
    cout << "Podaj nazwe pliku: ";
    getline(cin, nazwa_pliku);
    vector<int> A;
    if (!Wczytaj(nazwa_pliku, A) || A.empty())
    {
        cout << "Blad: nie udalo sie wczytac pliku! " << endl;
        return 1;
    }
    int k = Znajdz_k(A.size());
    if (k == 0)
    {
        cout << "Nie istnieje k, zgodne ze wzorem!" << endl;
        return 2;
    }
    auto czas_start = std::chrono::steady_clock::now();
    int L = *max_element(A.begin(), A.end());
    multiset<int> D;
    for (int v : A)
    {
        D.insert(v);
    }

    multiset<int>::iterator itL = D.find(L);
    if (itL == D.end())
    {
        cout << "Brak maksymalnej odleglosci w multizbiorze" << endl;
        return 4;
    }

    D.erase(itL);
    set<int> X;
    X.insert(0);
    X.insert(L);
    int max_val = *D.rbegin();
    int pierwszy_punkt = L - max_val;
    vector<int> usuniete_start;
    if (!wstaw_punkt(pierwszy_punkt, L, X, D, usuniete_start))
    {
        cout << "Blad: Nie udalo sie wstawic poczatkowego punktu wynikajacego z uproszczenia przeszukiwan." << endl;
        return 5;
    }
    int jest = 0;
    szukaj(L, k, X, D, 1, &jest);
    auto czas_end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(czas_end - czas_start);
    if (jest == 0)
    {
        cout << "Mapa dla podanego multizbioru nie istnieje! " << endl;
    }
    cout << "Czas: " << duration.count() << " mikrosekund\n";
    return 0;
}
