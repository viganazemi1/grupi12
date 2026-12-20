#pragma once
#include "Data.h"
#include <bcrypt.h>
#include <ctime>

bool pinValid(string pin) {
    if (pin.size() != 4) return false;
    for (int i = 0; i < 4; i++)
        if (pin[i] < '0' || pin[i] > '9') return false;
    return true;
}

// Pjesa e Windows per PIN-in. Ruajme vetem kripen dhe verifikuesin.
string kripaRe() {
    unsigned char bajte[16];
    if (BCryptGenRandom(0, bajte, 16, BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) return "";
    string s;
    for (int i = 0; i < 16; i++) s += dy(bajte[i] / 10) + to_string(bajte[i] % 10);
    return s;
}

string verifiko(string pin, string kripe) {
    if (!pinValid(pin) || kripe.size() != 48) return "";
    unsigned char kodi[4], shtesa[48], rezultat[32];
    for (int i = 0; i < 4; i++) kodi[i] = pin[i];
    for (int i = 0; i < 48; i++) shtesa[i] = kripe[i];
    BCRYPT_ALG_HANDLE alg[1];
    if (BCryptOpenAlgorithmProvider(alg, BCRYPT_SHA256_ALGORITHM, 0,
                                    BCRYPT_ALG_HANDLE_HMAC_FLAG) != 0) return "";
    int gjendja = BCryptDeriveKeyPBKDF2(alg[0], kodi, 4, shtesa, 48, 600000, rezultat, 32, 0);
    BCryptCloseAlgorithmProvider(alg[0], 0);
    if (gjendja != 0) return "";
    string s;
    for (int i = 0; i < 32; i++) s += dy(rezultat[i] / 10) + to_string(rezultat[i] % 10);
    return s;
}

bool vendosPin(Profil& p, string pin) {
    string kripe = kripaRe();
    string kodi = verifiko(pin, kripe);
    if (kodi.empty()) return false;
    p.kripa = kripe;
    p.verifikuesi = kodi;
    return true;
}

bool kontrollo(Profil& p, string pin) {
    int tani = int(time(0));
    if (p.deri > tani) {
        cout << "Profili i bllokuar. Prit " << p.deri - tani << " sekonda.\n";
        return false;
    }
    if (verifiko(pin, p.kripa) == p.verifikuesi && !p.verifikuesi.empty()) {
        p.gabime = 0;
        return true;
    }
    p.gabime++;
    if (p.gabime == 3) {
        p.deri = tani + 60;
        p.gabime = 0;
        cout << "Profili u bllokua per 60 sekonda.\n";
    }
    return false;
}

void regjistro() {
    if (sa == PERSONA) {
        cout << "U arrit kufiri i profileve.\n";
        return;
    }
    string emer = lexo("Emri unik");
    if (!emerValid(emer, 32) || gjej(emer) != -1) {
        cout << "Emri i pavlefshem ose i zene.\n";
        return;
    }
    string pin = lexo("PIN me 4 shifra");
    if (!pinValid(pin) || pin != lexo("Konfirmo PIN-in")) {
        cout << "PIN i pavlefshem ose i pakonfirmuar.\n";
        return;
    }
    if (!vendosPin(lista[sa], pin)) {
        cout << "Vendosja e PIN-it deshtoi.\n";
        return;
    }
    lista[sa].emri = emer;
    sa++;
    cout << "Profili u krijua.\n";
}

void kycu() {
    int i = gjej(lexo("Emri"));
    string pin = lexo("PIN-i");
    if (i < 0 || !kontrollo(lista[i], pin)) {
        cout << "Emri ose PIN-i gabim.\n";
        return;
    }
    aktiv = i;
    if (animime) {
        for (int j = 0; j < 3; j++) {
            cout << "." << flush;
            Sleep(90);
        }
        cout << "\n";
    }
}

void ndryshoPin(Profil& p) {
    if (!kontrollo(p, lexo("PIN-i aktual"))) {
        cout << "PIN-i nuk u pranua.\n";
        if (p.deri > time(0)) aktiv = -1;
        return;
    }
    string pin = lexo("PIN-i i ri");
    if (pinValid(pin) && pin == lexo("Konfirmo PIN-in") && vendosPin(p, pin))
        cout << "PIN-i u ndryshua.\n";
    else cout << "Ndryshimi deshtoi.\n";
}

void profili(Profil& p) {
    int depozita = 0, terheqje = 0;
    for (int i = 0; i < p.numer; i++) {
        if (p.histori[i].tipi == 1) depozita += p.histori[i].cent;
        if (p.histori[i].tipi == 2) terheqje += p.histori[i].cent;
    }
    cout << "Profili #" << aktiv + 1 << "  " << p.emri << "\nDepozita: " << para(depozita)
         << "\nTerheqje: " << para(terheqje) << "\n1. Ndrysho emrin\n0. Prapa\n";
    if (zgjedh(1) == 0) return;
    string emer = lexo("Emri i ri");
    if (emerValid(emer, 32) && gjej(emer) == -1) p.emri = emer;
    else cout << "Emri i pavlefshem ose i zene.\n";
}

void paneli(Profil& p) {
    titulli();
    cout << vija << "\nPerdoruesi: " << p.emri << "\nBilanci: " << para(p.bilanci)
         << "\nRezervuar: " << para(rezerva(p)) << '\n';
    int palexuar = 0, shpenzuar = 0;
    string muaj = muaji();
    for (int i = 0; i < p.numer; i++) {
        Veprim v = p.histori[i];
        if (!v.lexuar) palexuar++;
        if (v.tipi == 3 && v.data.substr(0,7) == muaj) shpenzuar += v.cent;
        if (i >= p.numer - 3) cout << "  " << lloj[v.tipi] << "  " << para(v.cent) << '\n';
    }
    if (p.muajiPlanit == muaj && p.plan[0] > 0)
        cout << "Buxheti: " << para(shpenzuar) << " / " << para(p.plan[0]) << '\n';
    cout << "Njoftime te reja: " << palexuar << '\n' << vija
         << "\n1. Depozito para\n2. Terhiq para\n3. Regjistro shpenzim\n4. Transfero para"
         << "\n5. Historiku i transaksioneve\n6. Kerko sipas kategorise"
         << "\n7. Synimi i kursimeve\n8. Raporti financiar\n9. Shkycu"
         << "\n10. Me shume mundesi\n0. Mbyll programin\n" << vija << '\n';
}
