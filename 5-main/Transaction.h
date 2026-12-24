#pragma once
#include "Data.h"

void transfero(Profil& p) {
    int marr = gjej(lexo("Emri i marresit"));
    if (marr < 0 || marr == aktiv) {
        cout << "Marres i pavlefshem.\n";
        return;
    }
    Profil& q = lista[marr];
    if (!kaVend(p) || !kaVend(q)) return;
    int cent = shuma();
    if (cent == 0) return;
    if (cent > p.bilanci || cent > hapesira(q)) {
        cout << "Kontrollo bilancin dhe kufirin e marresit.\n";
        return;
    }
    cout << "Transfero " << para(cent) << " te " << q.emri << "?\n1. Po\n0. Anulo\n";
    if (zgjedh(1) == 0) return;
    p.bilanci -= cent;
    q.bilanci += cent;
    shto(p, 4, cent, q.emri);
    shto(q, 5, cent, p.emri);
}

void shpenzo(Profil& p, bool kartele = false) {
    if (!kaVend(p)) return;
    if (kartele && p.ngrire) {
        cout << "Kartela eshte e ngrire.\n";
        return;
    }
    int k = zgjidhKategori();
    if (k == 0) return;
    int cent = shuma();
    if (cent == 0) return;
    if (cent > p.bilanci) {
        cout << "Bilanc i pamjaftueshem.\n";
        return;
    }
    string dita = sot();
    int sotPaguar = 0, total = 0, sipasGrupit = 0;
    for (int i = 0; i < p.numer; i++) {
        Veprim v = p.histori[i];
        if (v.tipi != 3 || v.data.substr(0,7) != dita.substr(0,7)) continue;
        if (v.kartele && v.data == dita) sotPaguar += v.cent;
        total += v.cent;
        if (v.grupi == k) sipasGrupit += v.cent;
    }
    if (kartele && p.limiti > 0 && sotPaguar + cent > p.limiti) {
        cout << "Tejkalohet limiti ditor.\n";
        return;
    }
    p.bilanci -= cent;
    shto(p, 3, cent, kategori[k], k, kartele);
    if (p.muajiPlanit == dita.substr(0,7)) {
        if (p.plan[0] > 0 && total + cent >= p.plan[0]) cout << "Buxheti mujor u arrit.\n";
        if (p.plan[k] > 0 && sipasGrupit + cent >= p.plan[k]) cout << "Limiti i kategorise u arrit.\n";
    }
}

void kartela(Profil& p) {
    cout << "Kartela provuese | ";
    if (p.ngrire) cout << "E ngrire\n";
    else cout << "Aktive\n";
    if (p.limiti > 0) cout << "Limiti ditor: " << para(p.limiti) << '\n';
    else cout << "Pa limit ditor\n";
    cout << "1. Ngrij\n2. Aktivizo\n3. Cakto limit\n4. Paguaj\n5. Hiq limitin\n0. Prapa\n";
    int n = zgjedh(5);
    if (n == 1) p.ngrire = true;
    if (n == 2) p.ngrire = false;
    if (n == 3) {
        int cent = shuma();
        if (cent > 0) p.limiti = cent;
    }
    if (n == 4) shpenzo(p, true);
    if (n == 5) p.limiti = 0;
}

string kodi(int i) {
    return to_string(aktiv + 1) + "-" + to_string(i + 1);
}

void rreshti(Profil& p, int i) {
    Veprim v = p.histori[i];
    cout << setw(8) << kodi(i) << setw(13) << v.data << setw(13) << lloj[v.tipi]
         << setw(17) << para(v.cent) << "  " << v.pershkrimi;
    if (v.kartele) cout << " (kartele)";
    cout << '\n';
}

struct Filter {
    string id, fjala, pala, data;
    int grupi = 0, tipi = 0, minimum = 0, maksimum = KUFI, rend = 0;
};

// Renditen vetem indekset, prandaj ID-te nuk ndryshojne.
void historia(Profil& p, Filter f) {
    int pozita[VEPRIME], n = 0;
    for (int i = 0; i < p.numer; i++) {
        Veprim v = p.histori[i];
        if (f.id != "" && f.id != kodi(i)) continue;
        if (f.grupi != 0 && v.grupi != f.grupi) continue;
        if (f.tipi != 0 && v.tipi != f.tipi) continue;
        if (v.cent < f.minimum || v.cent > f.maksimum) continue;
        if (v.data.find(f.data) != 0) continue;
        if (f.pala != "" && ((v.tipi != 4 && v.tipi != 5) || v.pershkrimi != f.pala)) continue;
        string tekst = v.data + " " + lloj[v.tipi] + " " + v.pershkrimi;
        if (f.fjala != kodi(i) && tekst.find(f.fjala) == string::npos) continue;
        pozita[n] = i;
        n++;
    }
    if (n == 0) {
        cout << "Nuk ka transaksione.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int a = pozita[i], b = pozita[j];
            int x = p.histori[a].cent, y = p.histori[b].cent;
            if ((f.rend == 1 && x > y) || (f.rend == 2 && x < y) || (f.rend == 3 && a < b)) {
                pozita[i] = b;
                pozita[j] = a;
            }
        }
    }
    cout << "      ID         Data        Lloji            Shuma  Pershkrimi\n";
    for (int i = 0; i < n; i++) rreshti(p, pozita[i]);
}

void kerko(Profil& p) {
    Filter f;
    cout << "1. ID, date, lloj ose pershkrim\n2. Kombino filtrat\n0. Prapa\n";
    int n = zgjedh(2);
    if (n == 0) return;
    if (n == 1) f.fjala = lexo("Kerko");
    else {
        cout << "Shtyp Enter per fushat e lira.\n";
        f.id = lexo("ID");
        f.pala = lexo("Emri i pales");
        f.data = lexo("Muaji VVVV-MM ose data VVVV-MM-DD");
        f.grupi = zgjidhKategori();
        for (int i = 0; i <= 7; i++) cout << i << ". " << lloj[i] << '\n';
        f.tipi = zgjedh(7);
        string a = lexo("Minimumi EUR");
        string b = lexo("Maksimumi EUR");
        if (a != "") f.minimum = neCent(a);
        if (b != "") f.maksimum = neCent(b);
        if (f.minimum < 0 || f.maksimum < f.minimum) {
            cout << "Interval i pavlefshem.\n";
            return;
        }
        cout << "1. Shuma ne rritje\n2. Shuma ne zbritje\n3. Me te rejat\n4. Me te vjetrat\n0. Pa renditje\n";
        f.rend = zgjedh(4);
    }
    historia(p, f);
}

void njoftimet(Profil& p) {
    if (p.numer == 0) {
        cout << "Nuk ka njoftime.\n";
        return;
    }
    for (int i = 0; i < p.numer; i++) {
        cout << i + 1;
        if (p.histori[i].lexuar) cout << " [Lexuar] ";
        else cout << " [I ri]   ";
        rreshti(p, i);
    }
    cout << "1. Sheno nje si te lexuar\n2. Sheno te gjitha\n0. Prapa\n";
    int n = zgjedh(2);
    if (n == 1) {
        cout << "Numri i njoftimit\n";
        int i = zgjedh(p.numer);
        if (i > 0) p.histori[i-1].lexuar = true;
    }
    if (n == 2)
        for (int i = 0; i < p.numer; i++) p.histori[i].lexuar = true;
}

string fatura(Profil& p, int i) {
    Veprim v = p.histori[i];
    string s = "SMARTMONEY | Fatura " + kodi(i) + " | " + v.data + "\n";
    s += p.emri + " | " + lloj[v.tipi] + " | " + v.pershkrimi + " | " + para(v.cent);
    if (v.kartele) s += " (kartele)";
    return s + "\n";
}

void eksporto(Profil& p) {
    string id = lexo("ID e transaksionit");
    for (int i = 0; i < p.numer; i++) {
        if (id != kodi(i)) continue;
        cout << fatura(p,i) << "1. Ruaj ne TXT\n0. Prapa\n";
        if (zgjedh(1) == 0) return;
        string emri = "fatura-" + id + ".txt";
        if (prove) emri = "prove-" + emri;
        ofstream dalje(emri);
        dalje << fatura(p,i);
        dalje.close();
        if (dalje) cout << "U ruajt " << emri << '\n';
        else cout << "Ruajtja deshtoi.\n";
        return;
    }
    cout << "ID nuk u gjet.\n";
}
