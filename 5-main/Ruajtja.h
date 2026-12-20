#pragma once
#include "Data.h"

string skedari() {
    if (prove) return "smart-prove.txt";
    return "smart-profile.txt";
}

// Shkruajme fillimisht ne nje skedar te perkohshem.
bool ruaj() {
    string emer = skedari();
    string kopje = emer + ".bak";
    string ri = emer + ".tmp";
    ofstream f(ri);
    f << "SM1 " << sa << '\n';
    for (int i = 0; i < sa; i++) {
        Profil& p = lista[i];
        f << quoted(p.emri) << ' ' << p.kripa << ' ' << p.verifikuesi << ' '
          << p.gabime << ' ' << p.deri << ' ' << p.bilanci << ' ' << p.synimi << ' '
          << p.limiti << ' ' << p.ngrire << ' ' << quoted(p.muajiPlanit) << '\n';
        for (int j = 0; j <= KATEGORI; j++) f << p.plan[j] << ' ';
        f << '\n';
        for (int j = 0; j < SYNIME; j++) {
            Synim s = p.fond[j];
            f << quoted(s.emri) << ' ' << s.objektivi << ' ' << s.kursyer << '\n';
        }
        f << p.numer << '\n';
        for (int j = 0; j < p.numer; j++) {
            Veprim v = p.histori[j];
            f << v.data << ' ' << v.tipi << ' ' << v.cent << ' ' << v.grupi << ' '
              << v.kartele << ' ' << v.lexuar << ' ' << quoted(v.pershkrimi) << '\n';
        }
    }
    f << "FUND\n";
    f.close();
    if (!f) return false;
    if (GetFileAttributesA(emer.c_str()) != INVALID_FILE_ATTRIBUTES)
        if (!CopyFileA(emer.c_str(), kopje.c_str(), false)) return false;
    return MoveFileExA(ri.c_str(), emer.c_str(), MOVEFILE_REPLACE_EXISTING);
}

bool brenda(int cent) {
    return cent >= 0 && cent <= KUFI;
}

bool ngarko() {
    sa = 0;
    aktiv = -1;
    for (int i = 0; i < PERSONA; i++) lista[i] = Profil();
    if (GetFileAttributesA(skedari().c_str()) == INVALID_FILE_ATTRIBUTES)
        return GetLastError() == ERROR_FILE_NOT_FOUND;
    ifstream f(skedari());
    string shenja;
    f >> shenja >> sa;
    if (!f || shenja != "SM1" || sa < 0 || sa > PERSONA) return false;
    for (int i = 0; i < sa; i++) {
        Profil& p = lista[i];
        f >> quoted(p.emri) >> p.kripa >> p.verifikuesi >> p.gabime >> p.deri
          >> p.bilanci >> p.synimi >> p.limiti >> p.ngrire >> quoted(p.muajiPlanit);
        if (!f || !emerValid(p.emri,32) || gjej(p.emri) != i || p.kripa.size() != 48 ||
            p.verifikuesi.size() != 96 || p.gabime < 0 || p.gabime > 2 ||
            !brenda(p.bilanci) || !brenda(p.synimi) || !brenda(p.limiti)) return false;
        for (int j = 0; j <= KATEGORI; j++) {
            f >> p.plan[j];
            if (!brenda(p.plan[j])) return false;
        }
        for (int j = 0; j < SYNIME; j++) {
            Synim& s = p.fond[j];
            f >> quoted(s.emri) >> s.objektivi >> s.kursyer;
            if (!brenda(s.objektivi) || !brenda(s.kursyer) || s.kursyer > s.objektivi) return false;
        }
        f >> p.numer;
        if (!f || hapesira(p) < 0 || p.numer < 0 || p.numer > VEPRIME) return false;
        for (int j = 0; j < p.numer; j++) {
            Veprim& v = p.histori[j];
            f >> v.data >> v.tipi >> v.cent >> v.grupi >> v.kartele >> v.lexuar >> quoted(v.pershkrimi);
            if (!f || v.tipi < 1 || v.tipi > 7 || !brenda(v.cent) || v.cent == 0 ||
                v.grupi < 0 || v.grupi > KATEGORI || v.data.size() != 10) return false;
        }
    }
    f >> shenja;
    return f && shenja == "FUND";
}
