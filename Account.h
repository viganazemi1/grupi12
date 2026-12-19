#pragma once
#include "Data.h"

class Account {
    Profil& p;
public:
    explicit Account(Profil& profili) : p(profili) {}
    bool depozito(long long cent) {
        if (cent <= 0 || cent > hapesira(p)) return false;
        regjistroLevizje(p, "Depozite", cent, "Arketim");
        p.bilanci += cent;
        return true;
    }
    bool terhiq(long long cent) {
        if (cent <= 0 || cent > p.bilanci) return false;
        regjistroLevizje(p, "Terheqje", cent, "Para ne dore");
        p.bilanci -= cent;
        return true;
    }
    bool caktoBuxhet(const std::string& muaj, long long cent, int kategori = -1) {
        if (!muajValid(muaj) || !vlere(cent) || kategori < -1 || kategori >= 8) return false;
        auto& b = p.buxhete[muaj];
        if (kategori == -1) b.total = cent;
        else b.limite[kategori] = cent;
        return true;
    }
    void ngrij(bool status) { p.ngrire = status; }
    bool limit(long long cent) {
        if (!vlere(cent)) return false;
        p.limitDitor = cent;
        return true;
    }
    long long depozita() const { return total(p, "Depozite"); }
    long long terheqje() const { return total(p, "Terheqje"); }
    void shfaq() const { std::cout << "Bilanci i " << p.emri << " = " << para(p.bilanci) << '\n'; }
};
