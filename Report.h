#pragma once
#include "Data.h"
#include <algorithm>

class Report {
public:
    bool krijoSynim(Profil& p, const std::string& emer, long long objektiv) const {
        if (emer.empty() || emer.size() > 40 || emer.front() == ' ' || emer.back() == ' ' ||
            !vlere(objektiv) || !objektiv) return false;
        for (unsigned char c : emer) if (c < 32 || c == 127) return false;
        for (const auto& g : p.synime) if (g.emri == emer) return false;
        p.synime.push_back({emer,objektiv,0});
        return true;
    }
    bool levizKursime(Profil& p, size_t i, long long cent, bool shto) const {
        if (i >= p.synime.size() || !vlere(cent) || !cent) return false;
        auto& g = p.synime[i];
        if (shto && (cent > p.bilanci || cent > g.objektivi - g.kursyer)) return false;
        if (!shto && cent > g.kursyer) return false;
        // Transferim i brendshem mes bilancit te lire dhe zarfit te synimit.
        regjistroLevizje(p,shto ? "Rezervim" : "Clirim",cent,g.emri);
        g.kursyer += shto ? cent : -cent;
        p.bilanci += shto ? -cent : cent;
        if (g.kursyer == g.objektivi) p.njoftime.push_back({"U realizua synimi: " + g.emri});
        return true;
    }
    bool fshiSynim(Profil& p, size_t i) const {
        if (i >= p.synime.size()) return false;
        if (p.synime[i].kursyer) levizKursime(p,i,p.synime[i].kursyer,false);
        p.synime.erase(p.synime.begin()+i);
        return true;
    }
    void asistent(const Profil& p) const {
        using namespace std;
        auto m = permbledh(p,muaji()), dje = permbledh(p,muaji(1));
        auto b = plani(p,muaji());
        cout << "ASISTENTI | " << muaji() << "\nTe hyra: " << para(m.hyrje)
             << " | Shpenzime: " << para(m.shpenzim) << '\n';
        auto i = max_element(m.kategori.begin(),m.kategori.end()) - m.kategori.begin();
        if (m.shpenzim) cout << "Kategoria kryesore: " << kategorite[i] << " ("
            << fixed << setprecision(1) << perqind(m.kategori[i],m.shpenzim) << "%).\n";
        if (b.total) cout << "Buxheti i perdorur: " << perqind(m.shpenzim,b.total)
            << "%. Mbetur: " << para(b.total-m.shpenzim) << ".\n";
        else cout << "Ende nuk keni caktuar buxhet per kete muaj.\n";
        auto diferenca = m.shpenzim-dje.shpenzim;
        cout << "Krahasuar me " << muaji(1) << ": " << para(std::abs(diferenca))
             << (diferenca < 0 ? " me pak" : " me shume") << " shpenzime.\n";
        cout << "Rezervim neto kete muaj: " << para(m.kursime) << ".\n";
        for (const auto& g : p.synime)
            cout << g.emri << ": " << perqind(g.kursyer,g.objektivi) << "% | mbeten "
                 << para(g.objektivi-g.kursyer) << ".\n";
        if (p.synimi) synimi(p);
    }
    void grafike(const Profil& p) const {
        using namespace std;
        auto m = permbledh(p,muaji());
        array<int,8> rend{0,1,2,3,4,5,6,7};
        for (int i = 0; i < 8; ++i)
            for (int j = i+1; j < 8; ++j)
                if (m.kategori[rend[j]] > m.kategori[rend[i]]) swap(rend[i],rend[j]);
        cout << "SHPENZIMET SIPAS KATEGORIVE | " << muaji() << '\n';
        for (int k : rend) cout << left << setw(14) << kategorite[k] << shiriti(m.kategori[k],m.shpenzim)
            << right << setw(7) << fixed << setprecision(1) << perqind(m.kategori[k],m.shpenzim) << "%\n";
        map<string,Mujor> muaj;
        for (const auto& l : p.historia) muaj[l.data.substr(0,7)] = {};
        muaj[muaji()] = {};
        long long shkalla = 0;
        for (auto& [data,v] : muaj) {
            v = permbledh(p,data);
            shkalla = max({shkalla,v.hyrje,v.shpenzim,abs(v.kursime)});
        }
        cout << "KRAHASIMI MUJOR | shkalla maksimale " << para(shkalla) << '\n';
        for (const auto& [data,v] : muaj) {
            cout << data << "  Hyrje    " << shiriti(v.hyrje,shkalla) << " " << para(v.hyrje)
                 << "\n         Shpenzim " << shiriti(v.shpenzim,shkalla) << " " << para(v.shpenzim)
                 << "\n         Kursime  " << shiriti(abs(v.kursime),shkalla) << " " << para(v.kursime) << '\n';
        }
    }
    bool caktoSynimin(Profil& p, long long cent) {
        if (cent <= 0 || cent > KUFI) return false;
        p.synimi = cent;
        return true;
    }
    void synimi(const Profil& p) const {
        if (!p.synimi) { std::cout << "Ende nuk keni synim.\n"; return; }
        std::cout << "Synimi: " << para(p.synimi) << " | Progresi: " << std::fixed
                  << std::setprecision(2) << 100.0 * p.bilanci / p.synimi << "%\n";
    }
    void shfaq(const Profil& p, std::string muaj = "", bool neRritje = true) const {
        using namespace std;
        long long hyrje = 0, shpenzime = 0, sipasKategorise[8]{};
        int numri = 0;
        vector<long long> shumat;
        for (const auto& l : p.historia) {
            if (l.data.compare(0, muaj.size(), muaj) != 0) continue;
            ++numri;
            if (l.lloji == "Depozite" || l.lloji == "Pranuar") hyrje += l.cent;
            if (l.lloji != "Shpenzim") continue;
            shpenzime += l.cent;
            shumat.push_back(l.cent);
            for (int i = 0; i < 8; ++i)
                if (l.pershkrim == kategorite[i]) sipasKategorise[i] += l.cent;
        }
        cout << "Transaksione: " << numri << "\nTe hyrat: " << para(hyrje)
             << "\nShpenzimet: " << para(shpenzime) << '\n';
        if (shumat.empty()) { cout << "Nuk ka shpenzime per kete periudhe.\n"; return; }
        // Renditja me perzgjedhje punon mbi nje kopje te shumave.
        for (size_t i = 0; i < shumat.size(); ++i) {
            size_t pozita = i;
            for (size_t j = i + 1; j < shumat.size(); ++j)
                if (shumat[j] < shumat[pozita]) pozita = j;
            swap(shumat[i], shumat[pozita]);
        }
        cout << "Minimumi: " << para(shumat.front()) << "\nMaksimumi: " << para(shumat.back())
             << "\nMesatarja: " << para((long double)shpenzime / shumat.size()) << '\n';
        if (!neRritje) reverse(shumat.begin(), shumat.end());
        cout << "Shpenzimet e renditura:";
        for (auto cent : shumat) cout << "  " << para(cent);
        cout << "\nKategoria           Pjesa e shpenzimeve\n";
        for (int i = 0; i < 8; ++i)
            cout << left << setw(20) << kategorite[i] << right << fixed << setprecision(2)
                 << 100.0 * sipasKategorise[i] / shpenzime << "%\n";
    }
};
