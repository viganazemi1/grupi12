#include "Transaction.h"

int main() {
    sa = 2;
    aktiv = 0;
    lista[0].emri = "Alina";
    lista[1].emri = "Alketa";
    lista[0].bilanci = 10000;
    shto(lista[0],1,10000,"Arketim");
    while (cin) {
        Profil& p = lista[aktiv];
        Filter f;
        cout << p.emri << " | " << para(p.bilanci)
             << "\n1. Shpenzim\n2. Transfero\n3. Histori\n4. Kategoria\n5. Nderro Alina / Alketa"
             << "\n6. Kartela\n7. Faturat\n8. Kerko\n9. Njoftimet\n0. Dil\n";
        int n = zgjedh(9);
        if (n == 0) break;
        if (n == 1) shpenzo(p);
        if (n == 2) transfero(p);
        if (n == 3) historia(p,f);
        if (n == 4) {
            f.grupi = zgjidhKategori();
            if (f.grupi > 0) historia(p,f);
        }
        if (n == 5) aktiv = 1 - aktiv;
        if (n == 6) kartela(p);
        if (n == 7) eksporto(p);
        if (n == 8) kerko(p);
        if (n == 9) njoftimet(p);
    }
    return 0;
}
