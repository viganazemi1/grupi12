#include "User.h"
#include "Account.h"
#include "Transaction.h"
#include "Report.h"

void menyjaTransaksioneve(Profil& p) {
    while (cin) {
        cout << "\nTransaksionet | " << p.emri << " | " << para(p.bilanci)
             << "\n1. Regjistro shpenzim\n2. Transfero para\n3. Historiku"
             << "\n4. Kerko sipas kategorise\n5. Kartela\n6. Eksporto fature"
             << "\n7. Kerko ne historik\n8. Njoftimet\n0. Prapa\n";

        int n = zgjedh(8);
        if (n == 0) return;
        if (n == 1) shpenzo(p);
        if (n == 2) transfero(p);
        if (n == 3) historia(p, Filter{});
        if (n == 4) {
            Filter f;
            f.grupi = zgjidhKategori();
            if (f.grupi > 0) historia(p, f);
        }
        if (n == 5) kartela(p);
        if (n == 6) eksporto(p);
        if (n == 7) kerko(p);
        if (n == 8) njoftimet(p);
    }
}

int main() {
    while (cin) {
        if (aktiv == -1) {
            titulli();

            cout << "1. Regjistrohu\n"
                 << "2. Kycu\n"
                 << "0. Dil\n";

            int n = zgjedh(2);

            if (n == 0) break;
            if (n == 1) regjistro();
            if (n == 2) kycu();
        }
        else {
            Llogaria llogaria(aktiv);
            Profil& p = lista[aktiv];

            cout << "\nPerdoruesi: " << p.emri << endl;
            llogaria.shfaq();

            cout << "1. Depozito\n"
                 << "2. Terhiq\n"
                 << "3. Buxheti\n"
                 << "4. Raporti\n"
                 << "5. Synimet\n"
                 << "6. Grafiket\n"
                 << "7. Asistenti\n"
                 << "8. Profili im\n"
                 << "9. Ndrysho PIN-in\n"
                 << "10. Shkycu\n"
                 << "11. Transaksionet\n"
                 << "0. Dil\n";

            int n = zgjedh(11);

            if (n == 0) break;
            if (n == 1) llogaria.depozito(shuma());
            if (n == 2) llogaria.terhiq(shuma());
            if (n == 3) buxheti(p);
            if (n == 4) raporti(p);
            if (n == 5) synimet(p);
            if (n == 6) krahaso(p, false);
            if (n == 7) krahaso(p, true);
            if (n == 8) profili(p);
            if (n == 9) ndryshoPin(p);
            if (n == 10) aktiv = -1;
            if (n == 11) menyjaTransaksioneve(p);
        }
    }

    return 0;
}
