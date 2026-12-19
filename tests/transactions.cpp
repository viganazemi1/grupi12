#include "../Transaction.h"
#include <cassert>
int main() {
    Profil a, b;
    a.id = 1; a.emri = "Arta"; a.bilanci = 5000;
    b.id = 2; b.emri = "Vigan"; b.bilanci = KUFI;
    Transaction t;
    assert(!t.transfero(a, a, 300) && !t.transfero(a, b, 1));
    b.bilanci = 0;
    assert(!t.transfero(a, b, 5100) && !t.transfero(a, b, 0));
    assert(t.transfero(a, b, 2000));
    assert(!t.shpenzo(a, 5, "Gabim") && !t.shpenzo(a, 3001, "Ushqim"));
    assert(t.shpenzo(a, 500, "Ushqim"));
    assert(a.bilanci == 2500 && b.bilanci == 2000);
    assert(a.historia[0].data == b.historia[0].data && a.historia[1].id == 2);
    std::ostringstream tekst;
    auto origjinal = std::cout.rdbuf(tekst.rdbuf());
    t.historia(a, "Ushqim", "1-2");
    std::cout.rdbuf(origjinal);
    assert(tekst.str().find("5.00 EUR") != std::string::npos);
    assert(tekst.str().find("Derguar") == std::string::npos);
    a.limitDitor = 600;
    assert(t.shpenzo(a,400,"Ushqim",true));
    assert(!t.shpenzo(a,201,"Transport",true));
    assert(t.shpenzo(a,200,"Transport",true));
    a.ngrire = true;
    assert(!t.shpenzo(a,1,"Ushqim",true) && t.shpenzo(a,1,"Ushqim"));
    assert(pagesaDitore(a,tani().substr(0,10)) == 600);
    Filter f;
    f.minimum = 200; f.maksimum = 500; f.lloj = "Shpenzim"; f.rend = 1;
    auto lista = t.kerko(a,f);
    assert(lista.size()==3 && lista.front().cent==200 && lista.back().cent==500);
    f.rend=2; assert(t.kerko(a,f).front().cent==500);
    f.kategori="Transport"; f.periudha=muaji(); f.emer="Arta"; f.id="1-4";
    assert(t.kerko(a,f).size()==1);
    f.emer="Gabim"; assert(t.kerko(a,f).empty());
    assert(t.fatura(a,a.historia.front()).find("Te: Vigan") != std::string::npos);
    assert(a.njoftime.size()==1 && b.njoftime.size()==1);
    std::cout << "OK - transferimet dhe kerkimi\n";
}
