#include "User.h"
#include "Account.h"
#include "Transaction.h"
#include "Report.h"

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
                 << "0. Dil\n";

            int n = zgjedh(10);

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
        }
    }

    return 0;
}
