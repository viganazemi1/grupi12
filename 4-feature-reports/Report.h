#pragma once
#include "Data.h"

double perqind(int pjese, int total) {
    if (total == 0) return 0;
    return 100.0 * pjese / total;
}

void raporti(Profil& p) {
    cout << "1. Gjithe periudha\n2. Raport mujor\n0. Prapa\n";
    int n = zgjedh(2);
    if (!n) return;
    string muaj;
    if (n == 2) {
        muaj = lexo("Muaji VVVV-MM");
        if (muaj.size() != 7 || muaj[4] != '-' || muaj.substr(5) < "01" || muaj.substr(5) > "12") {
            cout << "Muaj i pavlefshem.\n";
            return;
        }
        for (int i = 0; i < 7; i++)
            if (i != 4 && (muaj[i] < '0' || muaj[i] > '9')) {
                cout << "Muaj i pavlefshem.\n";
                return;
            }
    }
    cout << "1. Rend rrites\n2. Rend zbrites\n0. Prapa\n";
    int rend = zgjedh(2);
    if (!rend) return;
    int depozita = 0, hyrje = 0, shpenzime = 0, numer = 0, saVeprime = 0;
    int vlera[VEPRIME], grupet[KATEGORI + 1] = {};
    for (int i = 0; i < p.numer; i++) {
        Veprim v = p.histori[i];
        if (muaj != "" && v.data.substr(0,7) != muaj) continue;
        saVeprime++;
        if (v.tipi == 1) depozita += v.cent;
        if (v.tipi == 1 || v.tipi == 5) hyrje += v.cent;
        if (v.tipi == 3) {
            shpenzime += v.cent;
            grupet[v.grupi] += v.cent;
            vlera[numer] = v.cent;
            numer++;
        }
    }
    cout << "Transaksione: " << saVeprime << "\nDepozitat: " << para(depozita)
         << "\nTe hyrat: " << para(hyrje) << "\nShpenzimet: " << para(shpenzime) << '\n';
    if (numer == 0) {
        cout << "Nuk ka shpenzime per kete periudhe.\n";
        return;
    }
    // Shkembejme dy shuma kur e para eshte me e madhe.
    for (int i = 0; i < numer; i++) {
        for (int j = i + 1; j < numer; j++) {
            if (vlera[i] > vlera[j]) {
                int perkohshem = vlera[i];
                vlera[i] = vlera[j];
                vlera[j] = perkohshem;
            }
        }
    }
    cout << "Minimumi: " << para(vlera[0]) << "\nMaksimumi: " << para(vlera[numer-1])
         << "\nMesatarja: " << para((shpenzime + numer / 2) / numer) << "\nRenditja:\n";
    for (int i = 0; i < numer; i++) {
        if (rend == 1) cout << para(vlera[i]) << '\n';
        else cout << para(vlera[numer-1-i]) << '\n';
    }
    cout << fixed << setprecision(2);
    for (int i = 1; i <= KATEGORI; i++)
        if (grupet[i] > 0)
            cout << setw(14) << kategori[i] << setw(17) << para(grupet[i])
                 << setw(9) << perqind(grupet[i], shpenzime) << "%\n";
}

void synimet(Profil& p) {
    cout << fixed << setprecision(2);
    if (p.synimi > 0)
        cout << "Synimi: " << para(p.synimi) << " | Progresi: " << perqind(p.bilanci,p.synimi) << "%\n";
    for (int i = 0; i < SYNIME; i++) {
        Synim s = p.fond[i];
        if (s.objektivi > 0)
            cout << i + 1 << ". " << s.emri << "  " << para(s.kursyer) << " / "
                 << para(s.objektivi) << "  " << perqind(s.kursyer,s.objektivi) << "%\n";
    }
    cout << "1. Objektivi i bilancit\n2. Krijo synim me emer\n3. Shto kursime"
         << "\n4. Terhiq kursime\n5. Fshi synimin\n0. Prapa\n";
    int n = zgjedh(5);
    if (!n) return;
    if (n == 1) {
        int cent = shuma();
        if (cent > 0) {
            p.synimi = cent;
            cout << "Progresi: " << perqind(p.bilanci,cent) << "%\n";
        }
        return;
    }
    if (n == 2) {
        string emer = lexo("Emri i synimit");
        int vend = -1;
        for (int i = 0; i < SYNIME; i++) {
            if (p.fond[i].emri == emer) {
                cout << "Emri i zene ose bosh.\n";
                return;
            }
            if (vend == -1 && p.fond[i].objektivi == 0) vend = i;
        }
        if (!emerValid(emer,40) || vend == -1) {
            cout << "Kontrollo emrin dhe kufirin prej 5 synimesh.\n";
            return;
        }
        int cent = shuma();
        if (cent > 0) {
            p.fond[vend].emri = emer;
            p.fond[vend].objektivi = cent;
        }
        return;
    }
    cout << "Numri i synimit (0 per kthim)\n";
    int i = zgjedh(SYNIME) - 1;
    if (i < 0 || p.fond[i].objektivi == 0) return;
    Synim& s = p.fond[i];
    int cent = 0;
    if (n == 5) {
        cout << "Kthehen " << para(s.kursyer) << ". 1. Konfirmo  0. Anulo\n";
        if (!zgjedh(1)) return;
        cent = s.kursyer;
    } else cent = shuma();
    if (cent > 0 && !kaVend(p)) return;
    if (n == 3 && cent > 0 && cent <= p.bilanci && cent + s.kursyer <= s.objektivi) {
        p.bilanci -= cent;
        s.kursyer += cent;
        shto(p,6,cent,s.emri);
    } else if (n >= 4 && cent <= s.kursyer) {
        p.bilanci += cent;
        s.kursyer -= cent;
        if (cent > 0) shto(p,7,cent,s.emri);
        if (n == 5) s = Synim();
    } else cout << "Kontrollo shumen, bilancin dhe synimin.\n";
}

string shiriti(int cent, int shkalla) {
    int gjatesia = int(perqind(abs(cent),shkalla) / 5);
    return string(gjatesia, '#');
}

void krahaso(Profil& p, bool asistent) {
    // Rreshti eshte muaji. Kolonat jane hyrjet, shpenzimet dhe kursimet neto.
    int tabela[VEPRIME + 2][3] = {};
    string muaj[VEPRIME + 2] = {muaji(), muaji(1)};
    int nr = 2, grupet[KATEGORI + 1] = {};
    for (int i = 0; i < p.numer; i++) {
        Veprim v = p.histori[i];
        string data = v.data.substr(0,7);
        int r = 0;
        while (r < nr && muaj[r] != data) r++;
        if (r == nr) {
            muaj[r] = data;
            nr++;
        }
        if (v.tipi == 1 || v.tipi == 5) tabela[r][0] += v.cent;
        if (v.tipi == 3) {
            tabela[r][1] += v.cent;
            if (r == 0) grupet[v.grupi] += v.cent;
        }
        if (v.tipi == 6) tabela[r][2] += v.cent;
        if (v.tipi == 7) tabela[r][2] -= v.cent;
    }
    int kryesore = 1;
    for (int i = 1; i <= KATEGORI; i++) {
        if (grupet[i] > grupet[kryesore]) kryesore = i;
        if (grupet[i] > 0)
            cout << setw(14) << kategori[i] << " " << setw(20) << shiriti(grupet[i], tabela[0][1])
                 << " " << para(grupet[i]) << '\n';
    }
    if (asistent) {
        cout << "Muaji " << muaj[0] << "\nTe hyra: " << para(tabela[0][0])
             << "\nShpenzime: " << para(tabela[0][1]) << "\nKursime neto: " << para(tabela[0][2]) << '\n';
        if (tabela[0][1] > 0) cout << "Kategoria kryesore: " << kategori[kryesore] << '\n';
        if (p.muajiPlanit == muaj[0] && p.plan[0] > 0)
            cout << fixed << setprecision(2) << "Buxheti i perdorur: " << perqind(tabela[0][1],p.plan[0]) << "%\n";
        int ndryshimi = tabela[0][1] - tabela[1][1];
        cout << "Ndryshimi i shpenzimeve nga " << muaj[1] << ": " << para(ndryshimi) << '\n';
        for (int i = 0; i < SYNIME; i++) {
            Synim s = p.fond[i];
            if (s.objektivi > 0) cout << s.emri << " | Mbeten " << para(s.objektivi - s.kursyer) << '\n';
        }
        return;
    }
    int shkalla = 0;
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < 3; j++)
            if (abs(tabela[i][j]) > shkalla) shkalla = abs(tabela[i][j]);
    string etiketa[3] = {"Hyrje", "Shpenzime", "Kursime"};
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < 3; j++)
            cout << muaj[i] << setw(12) << etiketa[j] << setw(22) << shiriti(tabela[i][j],shkalla)
                 << setw(18) << para(tabela[i][j]) << '\n';
}
