#include "User.h"

int main() {
    while (cin) {
        if (aktiv == -1) {
            titulli();
            cout << "1. Regjistrohu\n2. Kycu\n0. Dil\n";
            int n = zgjedh(2);
            if (n == 0) break;
            if (n == 1) regjistro();
            else kycu();
        } else {
            cout << "Perdoruesi: " << lista[aktiv].emri
                 << "\n1. Profili im\n2. Ndrysho PIN-in\n3. Shkycu\n0. Dil\n";
            int n = zgjedh(3);
            if (n == 0) break;
            if (n == 1) profili(lista[aktiv]);
            if (n == 2) ndryshoPin(lista[aktiv]);
            if (n == 3) aktiv = -1;
        }
    }
    return 0;
}
