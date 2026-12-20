#include "User.h"
#include "Account.h"
#include "Transaction.h"
#include "Report.h"
#include "Ruajtja.h"

bool shembuj() {
    string emrat[4] = {"Vigan", "Alketa", "Alina", "Albiana"};
    sa = 4;
    for (int i = 0; i < sa; i++) {
        Profil& p = lista[i];
        p = Profil();
        p.emri = emrat[i];
        if (!vendosPin(p,"2468")) return false;
        p.muajiPlanit = muaji();
        p.plan[0] = 50000;
        p.plan[1] = 18000;
        p.fond[0].emri = "Laptop";
        p.fond[0].objektivi = 90000;
        p.fond[1].emri = "Udhetim";
        p.fond[1].objektivi = 60000;
        for (int j = 2; j >= 0; j--) {
            int fillimi = p.numer;
            int ushqim = 12000 + 300 * j;
            int hyrje = 62000 + 1000 * i + (j == 0 ? 2900 : 0);
            shto(p,1,hyrje,"Arketim");
            shto(p,3,ushqim,kategori[1],1);
            shto(p,3,6000,kategori[2],2);
            shto(p,3,13000,kategori[3],3);
            shto(p,6,10000,"Laptop");
            shto(p,6,5000,"Udhetim");
            p.fond[0].kursyer += 10000;
            p.fond[1].kursyer += 5000;
            p.bilanci += hyrje - ushqim - 34000;
            for (int k = fillimi; k < p.numer; k++) p.histori[k].data = muaji(j) + "-01";
        }
    }
    for (int i = 0; i < sa; i++) {
        int j = (i + 1) % sa;
        lista[i].bilanci -= 1500;
        lista[j].bilanci += 1500;
        shto(lista[i],4,1500,lista[j].emri);
        shto(lista[j],5,1500,lista[i].emri);
    }
    return ruaj();
}

void shtese(Profil& p) {
    cout << "1. Profili im\n2. Ndrysho PIN-in\n3. Buxheti\n4. Kartela\n"
         << "5. Grafiket\n6. Asistenti\n7. Njoftimet\n8. Faturat\n9. Kerkim i detajuar\n0. Prapa\n";
    switch (zgjedh(9)) {
        case 1: profili(p); break;
        case 2: ndryshoPin(p); break;
        case 3: buxheti(p); break;
        case 4: kartela(p); break;
        case 5: krahaso(p,false); break;
        case 6: krahaso(p,true); break;
        case 7: njoftimet(p); break;
        case 8: eksporto(p); break;
        case 9: kerko(p); break;
        default: break;
    }
}

void vepro(Profil& p, int n) {
    Llogaria llogaria(aktiv);
    Filter f;
    int paraVeprimit = p.numer;
    switch (n) {
        case 1: llogaria.depozito(shuma()); break;
        case 2: llogaria.terhiq(shuma()); break;
        case 3: shpenzo(p); break;
        case 4: transfero(p); break;
        case 5: historia(p,f); break;
        case 6:
            f.grupi = zgjidhKategori();
            if (f.grupi > 0) historia(p,f);
            break;
        case 7: synimet(p); break;
        case 8: raporti(p); break;
        case 9: aktiv = -1; break;
        case 10: shtese(p); break;
        default: break;
    }
    if (p.numer > paraVeprimit) cout << fatura(p,p.numer-1);
}

bool programi() {
    if (!ngarko()) return false;
    if (prove && sa == 0 && !shembuj()) return false;
    do {
        if (aktiv == -1) {
            hyrja();
            if (prove) cout << "Prove | Vigan, Alketa, Alina, Albiana | PIN 2468\n"
                            << "3. Rivendos shembujt | 0. Kthehu\n";
            int n = zgjedh(4);
            if (n == 0) {
                if (!prove || !cin) break;
                prove = false;
                if (!ngarko()) return false;
                continue;
            }
            if (n == 1) regjistro();
            if (n == 2) kycu();
            if (n == 3) {
                if (prove) {
                    cout << "Rivendos llogarite provuese? 1. Po  0. Jo\n";
                    if (zgjedh(1) && !shembuj()) return false;
                } else {
                    prove = true;
                    if (!ngarko()) return false;
                    if (sa == 0 && !shembuj()) return false;
                }
                continue;
            }
            if (n == 4) animime = !animime;
        } else {
            paneli(lista[aktiv]);
            int n = zgjedh(10);
            if (n == 0) break;
            vepro(lista[aktiv],n);
        }
        if (!ruaj()) return false;
    } while (cin);
    return true;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    for (int i = 1; i < __argc; i++) {
        string opsion = __argv[i];
        if (opsion == "--demo") prove = true;
        else if (opsion == "--pa-animacione") animime = false;
        else {
            cout << "Opsion i panjohur.\n";
            return 1;
        }
    }
    HANDLE kyci = CreateMutexA(0,false,"Local\\SmartMoneySimpleGrupi12");
    if (!kyci || GetLastError() == ERROR_ALREADY_EXISTS) {
        cout << "Nuk mund te hapen dy kopje te programit.\n";
        return 1;
    }
    bool sukses = programi();
    CloseHandle(kyci);
    if (!sukses) {
        cout << "Gabim gjate leximit ose ruajtjes. Kontrollo skedarin " << skedari() << ".\n";
        return 1;
    }
    return 0;
}
