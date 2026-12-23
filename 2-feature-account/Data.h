#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <windows.h>
using namespace std;

#define PERSONA 20
#define VEPRIME 200
#define KUFI 10000000
#define SYNIME 5
#define KATEGORI 8

string kategori[KATEGORI + 1] = {"Gjithsej", "Ushqim", "Transport", "Fatura",
    "Blerje", "Argetim", "Shendetesi", "Edukim", "Te tjera"};
string lloj[8] = {"Te gjitha", "Depozite", "Terheqje", "Shpenzim",
    "Derguar", "Pranuar", "Rezervim", "Rikthim"};

struct Veprim {
    string data, pershkrimi;
    int tipi = 0, cent = 0, grupi = 0;
    bool kartele = false, lexuar = false;
};

struct Synim {
    string emri;
    int objektivi = 0, kursyer = 0;
};

struct Profil {
    string emri, kripa, verifikuesi, muajiPlanit;
    int gabime = 0, deri = 0;
    int bilanci = 0, synimi = 0, limiti = 0;
    bool ngrire = false;
    int plan[KATEGORI + 1] = {};
    Synim fond[SYNIME];
    Veprim histori[VEPRIME];
    int numer = 0;
};

// Indeksi i profilit aktiv perdoret ne te gjitha menyte.
Profil lista[PERSONA];
int sa = 0, aktiv = -1;
bool prove = false, animime = true;
string vija = "========================================";

string lexo(string pyetja) {
    string tekst;
    cout << pyetja << ": ";
    getline(cin, tekst);
    return tekst;
}

int zgjedh(int fund) {
    while (cin) {
        string s = lexo("Zgjedhja juaj");
        if (!cin) return 0;
        for (int i = 0; i <= fund; i++)
            if (s == to_string(i)) return i;
        cout << "Zgjidh nga 0 deri ne " << fund << ".\n";
    }
    return 0;
}

bool emerValid(string s, int kufiri) {
    if (s.empty() || int(s.size()) > kufiri || s.front() == ' ' || s.back() == ' ') return false;
    for (int i = 0; i < int(s.size()); i++)
        if (s[i] >= 0 && s[i] < ' ') return false;
    return true;
}

// Ndertojme eurot shifer pas shifre, pa rrumbullakim.
int neCent(string s) {
    int euro = 0, cent = 0, shifra = 0;
    bool presje = false;
    for (int i = 0; i < int(s.size()); i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            if (presje) {
                shifra++;
                if (shifra > 2) return -1;
                cent = cent * 10 + (c - '0');
            } else {
                euro = euro * 10 + (c - '0');
                if (euro > KUFI / 100) return -1;
            }
        } else if ((c == '.' || c == ',') && !presje && i > 0) {
            presje = true;
        } else return -1;
    }
    if (s.empty() || (presje && shifra == 0)) return -1;
    if (shifra == 1) cent *= 10;
    int vlera = euro * 100 + cent;
    if (vlera > KUFI) return -1;
    return vlera;
}

int shuma() {
    int cent = neCent(lexo("Shuma ne EUR"));
    if (cent <= 0) {
        cout << "Shkruaj nga 0.01 deri ne 100000.00 EUR.\n";
        return 0;
    }
    return cent;
}

string para(int cent) {
    if (cent < 0) return "-" + para(-cent);
    string pjesa = to_string(cent % 100);
    if (cent % 100 < 10) pjesa = "0" + pjesa;
    return to_string(cent / 100) + "." + pjesa + " EUR";
}

string dy(int n) {
    if (n < 10) return "0" + to_string(n);
    return to_string(n);
}

string sot() {
    SYSTEMTIME kohe[1];
    GetLocalTime(kohe);
    return to_string(kohe[0].wYear) + "-" + dy(kohe[0].wMonth) + "-" + dy(kohe[0].wDay);
}

string muaji(int paraSot = 0) {
    string s = sot();
    int vit = stoi(s.substr(0, 4));
    int m = stoi(s.substr(5, 2)) - paraSot;
    if (m <= 0) {
        m += 12;
        vit--;
    }
    return to_string(vit) + "-" + dy(m);
}

int gjej(string emer) {
    for (int i = 0; i < sa; i++)
        if (lista[i].emri == emer) return i;
    return -1;
}

int rezerva(Profil& p) {
    int total = 0;
    for (int i = 0; i < SYNIME; i++) total += p.fond[i].kursyer;
    return total;
}

int hapesira(Profil& p) {
    return KUFI - p.bilanci - rezerva(p);
}

int zgjidhKategori() {
    for (int i = 1; i <= KATEGORI; i++)
        cout << i << ". " << kategori[i] << '\n';
    cout << "0. Prapa ose pa filter\n";
    return zgjedh(KATEGORI);
}

// Kontrolli kryhet para ndryshimit te bilancit.
bool kaVend(Profil& p) {
    if (p.numer < VEPRIME) return true;
    cout << "Historiku i " << p.emri << " eshte plot.\n";
    return false;
}

void shto(Profil& p, int tipi, int cent, string tekst, int grupi = 0, bool kartele = false) {
    Veprim v;
    v.tipi = tipi;
    v.cent = cent;
    v.data = sot();
    v.pershkrimi = tekst;
    v.grupi = grupi;
    v.kartele = kartele;
    p.histori[p.numer] = v;
    p.numer++;
}

void titulli() {
    cout << "\n" << vija << "\n" << setw(25) << "SMARTMONEY" << "\n";
}

void hyrja() {
    titulli();
    cout << "   Menaxhimi i Financave Personale\n" << vija
         << "\n1. Regjistrohu\n2. Kycu\n3. Llogarite provuese\n4. Animacionet";
    if (animime) cout << " (aktive)";
    else cout << " (joaktive)";
    cout << "\n0. Dil\n" << vija << '\n';
}

