#include "../Report.h"
#include <cassert>
int main() {
    Profil p;
    Report r;
    assert(!r.caktoSynimin(p, 0) && r.caktoSynimin(p, 10000));
    p.bilanci = 5000;
    p.historia = {{"Depozite",6500,"Arketim",1,"2026-11-01 09:00:00"},
                  {"Shpenzim",500,"Transport",2,"2026-12-01 10:00:00"},
                  {"Shpenzim",1000,"Ushqim",3,"2026-12-02 09:00:00"}};
    std::ostringstream tekst;
    auto origjinal = std::cout.rdbuf(tekst.rdbuf());
    r.shfaq(p, "2026-12", false);
    r.synimi(p);
    std::cout.rdbuf(origjinal);
    for (auto s : {"Transaksione: 2", "Te hyrat: 0.00", "Minimumi: 5.00", "Maksimumi: 10.00",
                   "Mesatarja: 7.50", "10.00 EUR  5.00 EUR", "66.67%", "50.00%"})
        assert(tekst.str().find(s) != std::string::npos);
    assert(p.historia[1].cent == 500);
    Profil bosh;
    assert(!permbledh(bosh,muaji()).shpenzim && perqind(0,0)==0);
    assert(r.krijoSynim(p,"Laptop",1000) && !r.krijoSynim(p,"Laptop",1000));
    assert(r.krijoSynim(p,"Liber",500) && !r.levizKursime(p,1,501,true));
    assert(r.levizKursime(p,0,1000,true) && p.njoftime.size()==1);
    assert(p.bilanci==4000 && rezervuar(p)==1000);
    assert(!r.levizKursime(p,0,1001,false) && r.levizKursime(p,0,200,false));
    assert(r.fshiSynim(p,0) && p.bilanci==5000 && rezervuar(p)==0);
    assert(permbledh(p,muaji()).kursime==0);
    std::cout << "OK - raporti mujor dhe synimi\n";
}
