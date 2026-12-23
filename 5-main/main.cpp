#include "Account.h"
#include "Report.h"

int main() {
    Llogaria llogaria(0);
    Profil& p = lista[0];

    p.emri = "Albiana";
    shto(p, 1, 10000, "Arketim");
    shto(p, 3, 1500, "Ushqim", 1);
    shto(p, 3, 500, "Transport", 2);
    p.bilanci = 8000;

    while (cin) {
        llogaria.shfaq();

        cout << "1. Depozito\n"
             << "2. Terhiq\n"
             << "3. Buxheti\n"
             << "4. Raporti\n"
             << "5. Synimet\n"
             << "6. Grafiket\n"
             << "7. Asistenti\n"
             << "0. Dil\n";

        int n = zgjedh(7);

        if (n == 0) break;
        if (n == 1) llogaria.depozito(shuma());
        if (n == 2) llogaria.terhiq(shuma());
        if (n == 3) buxheti(p);
        if (n == 4) raporti(p);
        if (n == 5) synimet(p);
        if (n == 6) krahaso(p, false);
        if (n == 7) krahaso(p, true);
    }

    return 0;
}