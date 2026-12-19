#include "../Account.h"
#include <cassert>
int main() {
    for (auto s : {"", "0", "-1", "2.", "2.345", "1e2", "2x", "10000000000.01"})
        assert(lexoCent(s) == -1);
    assert(lexoCent("0.01") == 1 && lexoCent("25.5") == 2550);
    assert(lexoCent("10000000000") == KUFI);
    Profil p;
    Account a(p);
    assert(a.depozito(KUFI) && !a.depozito(1));
    assert(!a.terhiq(KUFI+1) && !a.depozito(-1));
    assert(a.terhiq(KUFI) && !a.terhiq(1));
    assert(p.bilanci == 0 && a.depozita() == KUFI && a.terheqje() == KUFI);
    assert(p.historia.size() == 2);
    assert(a.caktoBuxhet("2026-12",10000) && a.caktoBuxhet("2026-12",2000,0));
    assert(!a.caktoBuxhet("2026-13",100) && !a.caktoBuxhet("2026-12",100,8));
    assert(plani(p,"2026-12").limite[0] == 2000 && !plani(p,"2027-01").total);
    for (int i=0; i<4; ++i) {
        int pragje[] = {49,50,80,100};
        assert(niveli(pragje[i],100) == i);
    }
    a.ngrij(true); assert(!gabimKartele(p,1).empty());
    a.ngrij(false); assert(a.limit(1000) && gabimKartele(p,1000).empty());
    assert(!gabimKartele(p,1001).empty());
    p.synime.push_back({"Laptop",500,500});
    assert(!a.depozito(KUFI) && a.depozito(KUFI-500));
    std::cout << "OK - llogaria dhe centet\n";
}
