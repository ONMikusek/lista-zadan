#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Zadanie {
    bool zrobione;
    string tresc;
};

vector<Zadanie> zadania;
const string PLIK = "zadania.txt";

int wczytajLiczbe() {
    string linia;
    getline(cin, linia);
    try {
        return stoi(linia);
    } catch (...) {
        return -1;
    }
}

void zapisz() {
    ofstream plik(PLIK);
    for (const Zadanie& z : zadania) {
        plik << (z.zrobione ? 1 : 0) << "|" << z.tresc << "\n";
    }
}

void wczytaj() {
    ifstream plik(PLIK);
    string linia;
    while (getline(plik, linia)) {
        if (linia.size() < 3 || linia[1] != '|') continue;
        Zadanie z;
        z.zrobione = (linia[0] == '1');
        z.tresc = linia.substr(2);
        zadania.push_back(z);
    }
}

void pokaz() {
    cout << "\n--- TWOJE ZADANIA ---\n";
    if (zadania.empty()) {
        cout << "(brak zadan)\n";
        return;
    }
    for (size_t i = 0; i < zadania.size(); i++) {
        cout << i + 1 << ". [" << (zadania[i].zrobione ? 'x' : ' ') << "] "
             << zadania[i].tresc << "\n";
    }
}

void dodaj() {
    Zadanie z;
    cout << "Tresc zadania: ";
    getline(cin, z.tresc);
    if (z.tresc.empty()) {
        cout << "Puste zadanie - anulowano.\n";
        return;
    }
    z.zrobione = false;
    zadania.push_back(z);
    zapisz();
    cout << "Dodano!\n";
}

void oznacz() {
    pokaz();
    if (zadania.empty()) return;
    cout << "Numer zadania do oznaczenia: ";
    int n = wczytajLiczbe();
    if (n < 1 || n > (int)zadania.size()) {
        cout << "Zly numer.\n";
        return;
    }
    zadania[n - 1].zrobione = true;
    zapisz();
    cout << "Oznaczono jako zrobione.\n";
}

void usun() {
    pokaz();
    if (zadania.empty()) return;
    cout << "Numer zadania do usuniecia: ";
    int n = wczytajLiczbe();
    if (n < 1 || n > (int)zadania.size()) {
        cout << "Zly numer.\n";
        return;
    }
    zadania.erase(zadania.begin() + n - 1);
    zapisz();
    cout << "Usunieto.\n";
}

int main() {
    wczytaj();

    int wybor;
    do {
        cout << "\n===== LISTA ZADAN =====\n";
        cout << "1. Pokaz zadania\n";
        cout << "2. Dodaj zadanie\n";
        cout << "3. Oznacz jako zrobione\n";
        cout << "4. Usun zadanie\n";
        cout << "0. Wyjscie\n";
        cout << "Wybor: ";
        wybor = wczytajLiczbe();

        switch (wybor) {
            case 1: pokaz();  break;
            case 2: dodaj();  break;
            case 3: oznacz(); break;
            case 4: usun();   break;
            case 0: cout << "Do widzenia!\n"; break;
            default: cout << "Nieznana opcja.\n";
        }
    } while (wybor != 0);

    return 0;
}
