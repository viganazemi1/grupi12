#pragma once
#include "Data.h"

class Llogaria {
private:
    int indeksi;
public:
    Llogaria(int i) {
        indeksi = i;
    }

    void shfaq() {
        cout << "Bilanci: " << para(lista[indeksi].bilanci) << '\n';
    }

    void depozito(int cent) {
        Profil& p = lista[indeksi];
        if (cent <= 0 || !kaVend(p)) return;
        if (cent > hapesira(p)) {
            cout << "Tejkalohet kufiri i bilancit.\n";
            return;
        }
        p.bilanci += cent;
        shto(p, 1, cent, "Arketim");
    }

    void terhiq(int cent) {
        Profil& p = lista[indeksi];
        if (cent <= 0 || !kaVend(p)) return;
        if (cent > p.bilanci) {
            cout << "Bilanc i pamjaftueshem.\n";
            return;
        }
        p.bilanci -= cent;
        shto(p, 2, cent, "Para ne dore");
    }
};

void buxheti(Profil& p) {
    string muaj = muaji();
    if (p.muajiPlanit != muaj) {
        p.muajiPlanit = muaj;
        for (int i = 0; i <= KATEGORI; i++) p.plan[i] = 0;
    }
    int perdorur[KATEGORI + 1] = {};
    for (int i = 0; i < p.numer; i++) {
        Veprim v = p.histori[i];
        if (v.tipi != 3 || v.data.substr(0,7) != muaj) continue;
        perdorur[0] += v.cent;
        perdorur[v.grupi] += v.cent;
    }
    cout << "Buxheti " << muaj << " | Shpenzuar / Planifikuar\n";
    for (int i = 0; i <= KATEGORI; i++) {
        cout << setw(14) << kategori[i] << setw(17) << para(perdorur[i]);
        if (p.plan[i] == 0) cout << " / Pa limit";
        else {
            cout << " / " << para(p.plan[i]);
            if (perdorur[i] >= p.plan[i]) cout << "  Limiti u arrit";
            else if (perdorur[i] >= 0.8 * p.plan[i]) cout << "  Prane limitit";
        }
        cout << '\n';
    }
    cout << "1. Buxheti mujor\n2. Limiti i kategorise\n0. Prapa\n";
    int n = zgjedh(2);
    if (n == 0) return;
    int k = 0;
    if (n == 2) {
        k = zgjidhKategori();
        if (k == 0) return;
    }
    int vlere = neCent(lexo("Limiti ne EUR (0 e heq)"));
    if (vlere >= 0) p.plan[k] = vlere;
    else cout << "Shume e pavlefshme.\n";
}
