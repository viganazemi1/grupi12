#include "Account.h"

int main() {
    Llogaria llogaria(0);
    lista[0].emri = "Alketa";
    while (cin) {
        llogaria.shfaq();
        cout << "1. Depozito\n2. Terhiq\n3. Buxheti\n0. Dil\n";
        int n = zgjedh(3);
        if (n == 0) break;
        if (n == 1) llogaria.depozito(shuma());
        if (n == 2) llogaria.terhiq(shuma());
        if (n == 3) buxheti(lista[0]);
    }
    return 0;
}
