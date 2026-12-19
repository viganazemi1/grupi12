#pragma once
#include "Data.h"
#include <algorithm>
#include <fstream>
#include <filesystem>

struct Filter {
    std::string id, emer, periudha, kategori, lloj;
    long long minimum = 0, maksimum = KUFI;
    int rend = 0; // 0: historiku, 1/2: shuma, 3/4: data.
};
inline std::string idLevizje(const Profil& p, const Levizje& l) {
    return std::to_string(p.id) + "-" + std::to_string(l.id);
}

class Transaction {
public:
    bool shpenzo(Profil& p, long long cent, const std::string& k, bool meKartele = false) {
        if (meKartele && !gabimKartele(p,cent).empty()) return false;
        if (cent <= 0 || cent > p.bilanci ||
            std::find(std::begin(kategorite), std::end(kategorite), k) == std::end(kategorite))
            return false;
        regjistroLevizje(p, "Shpenzim", cent, k);
        p.historia.back().kartele = meKartele;
        p.bilanci -= cent;
        auto muaj = p.historia.back().data.substr(0,7);
        auto m = permbledh(p, muaj);
        auto b = plani(p, muaj);
        auto njofto = [&](long long shpenzuar, long long limit, const std::string& emer) {
            if (niveli(shpenzuar, limit) > niveli(shpenzuar-cent, limit))
                p.njoftime.push_back({emer + " ka arritur " +
                    std::to_string((shpenzuar*100)/limit) + "% te limitit."});
        };
        njofto(m.shpenzim, b.total, "Buxheti mujor");
        for (int i = 0; i < 8; ++i)
            if (kategorite[i] == k) njofto(m.kategori[i], b.limite[i], k);
        return true;
    }
    bool transfero(Profil& nga, Profil& te, long long cent) {
        if (&nga == &te || cent <= 0 || cent > nga.bilanci || cent > hapesira(te))
            return false;
        std::string data = tani();
        regjistroLevizje(nga, "Derguar", cent, te.emri, data);
        regjistroLevizje(te, "Pranuar", cent, nga.emri, data);
        nga.bilanci -= cent;
        te.bilanci += cent;
        nga.njoftime.push_back({"U derguan " + para(cent) + " te " + te.emri});
        te.njoftime.push_back({"Pranuat " + para(cent) + " nga " + nga.emri});
        return true;
    }
    std::vector<Levizje> kerko(const Profil& p, const Filter& f) const {
        std::vector<Levizje> gjetur;
        for (const auto& l : p.historia) {
            bool pale = l.lloji == "Derguar" || l.lloji == "Pranuar";
            if (!f.id.empty() && idLevizje(p,l) != f.id) continue;
            if (!f.emer.empty() && f.emer != l.pronari && f.emer != p.emri && !(pale && f.emer == l.pershkrim)) continue;
            if (l.data.compare(0,f.periudha.size(),f.periudha) != 0) continue;
            if (!f.kategori.empty() && (l.lloji != "Shpenzim" || l.pershkrim != f.kategori)) continue;
            if (!f.lloj.empty() && l.lloji != f.lloj) continue;
            if (l.cent >= f.minimum && l.cent <= f.maksimum) gjetur.push_back(l);
        }
        // Futim secilin element ne poziten e duhur, duke ruajtur radhen e barazimeve.
        for (size_t i = 1; i < gjetur.size() && f.rend; ++i) {
            size_t j = i;
            while (j > 0) {
                const auto& a = gjetur[j];
                const auto& b = gjetur[j-1];
                bool para = f.rend == 1 ? a.cent < b.cent : f.rend == 2 ? a.cent > b.cent :
                            f.rend == 3 ? a.data > b.data : a.data < b.data;
                if (!para) break;
                std::swap(gjetur[j],gjetur[j-1]); --j;
            }
        }
        return gjetur;
    }
    std::string fatura(const Profil& p, const Levizje& l) const {
        std::string pronari = l.pronari.empty() ? p.emri : l.pronari;
        bool hyrje = l.lloji == "Depozite" || l.lloji == "Pranuar" || l.lloji == "Clirim";
        std::ostringstream s;
        s << "+-------------- SMARTMONEY --------------+\n"
          << "FATURE | " << idLevizje(p,l) << " | " << l.lloji
          << "\nNga: " << (hyrje ? l.pershkrim : pronari)
          << "\nTe: " << (hyrje ? pronari : l.pershkrim)
          << "\nShuma: " << para(l.cent) << "\nData: " << l.data
          << "\nStatusi: U krye\n+----------------------------------------+\n";
        return s.str();
    }
    bool eksporto(const Profil& p, const Levizje& l, const std::filesystem::path& dosje) const {
        std::error_code gabim;
        std::filesystem::create_directories(dosje,gabim);
        if (gabim) return false;
        std::ofstream out(dosje / ("fatura-" + idLevizje(p,l) + ".txt"));
        out << fatura(p,l);
        out.close();
        return bool(out);
    }
    void tabela(const Profil& p, const std::vector<Levizje>& lista) const {
        using namespace std;
        size_t col = 4;
        for (const auto& l : lista) col = max(col,idLevizje(p,l).size());
        cout << left << setw(int(col)+2) << "ID" << setw(21) << "Data dhe ora" << setw(12) << "Lloji"
             << right << setw(18) << "Shuma" << "  Pershkrimi\n";
        for (const auto& l : lista)
            cout << left << setw(int(col)+2) << idLevizje(p,l) << setw(21) << l.data << setw(12) << l.lloji
                 << right << setw(18) << para(l.cent) << "  " << l.pershkrim << '\n';
        if (lista.empty()) cout << "Nuk ka levizje.\n";
    }
    void historia(const Profil& p, std::string kategori = "", std::string kerkim = "") const {
        using namespace std;
        vector<Levizje> gjetur;
        for (const auto& l : p.historia) {
            string id = to_string(p.id) + "-" + to_string(l.id);
            if (!kategori.empty() && (l.lloji != "Shpenzim" || l.pershkrim != kategori)) continue;
            if (!kerkim.empty() && id != kerkim && l.data.find(kerkim) == string::npos &&
                l.lloji.find(kerkim) == string::npos && l.pershkrim.find(kerkim) == string::npos) continue;
            gjetur.push_back(l);
        }
        tabela(p,gjetur);
    }
};
