#include "Report.h"

int main() {
    Profil& p = lista[0];
    p.emri = "Albiana";
    shto(p,1,10000,"Arketim");
    shto(p,3,1500,"Ushqim",1);
    shto(p,3,500,"Transport",2);
    p.bilanci = 8000;
    while (cin) {
        cout << "Bilanci: " << para(p.bilanci)
             << "\n1. Raporti\n2. Synimet\n3. Grafiket\n4. Asistenti\n0. Dil\n";
        int n = zgjedh(4);
        if (n == 0) break;
        if (n == 1) raporti(p);
        if (n == 2) synimet(p);
        if (n == 3) krahaso(p,false);
        if (n == 4) krahaso(p,true);
    }
    return 0;
}
