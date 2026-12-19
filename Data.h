#pragma once
#include <ctime>
#include <algorithm>
#include <array>
#include <map>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#define MAX_USERS 20
constexpr long long KUFI = 1000000000000LL;
inline const std::string kategorite[] = {"Ushqim", "Transport", "Fatura", "Blerje",
                                         "Argëtim", "Shëndetësi", "Edukim", "Të tjera"};

struct Levizje {
    std::string lloji;
    long long cent;
    std::string pershkrim;
    int id = 0; // Numri rendor brenda historikut te pronarit.
    std::string data;
    std::string pronari{};
    bool kartele = false;
};

struct Synim {
    std::string emri;
    long long objektivi = 0, kursyer = 0;
};
struct Buxhet {
    long long total = 0;
    std::array<long long, 8> limite{};
};
struct Njoftim {
    std::string tekst;
    bool lexuar = false;
};
struct Profil {
    std::string emri, kripe, verifikues;
    int id = 0;
    int gabime = 0;
    long long bllokuarDeri = 0;
    long long bilanci = 0, synimi = 0;
    std::vector<Levizje> historia;
    std::map<std::string, Buxhet> buxhete;
    std::vector<Synim> synime;
    std::vector<Njoftim> njoftime;
    bool ngrire = false;
    long long limitDitor = 0; // Zero do te thote pa limit te caktuar.
};

inline std::string tani() {
    std::time_t koha = std::time(nullptr);
    std::ostringstream s;
    s << std::put_time(std::localtime(&koha), "%Y-%m-%d %H:%M:%S");
    return s.str();
}

inline void regjistroLevizje(Profil& p, const std::string& lloj, long long cent,
                             const std::string& detaje, const std::string& data = tani()) {
    p.historia.push_back({lloj, cent, detaje, int(p.historia.size()) + 1, data, p.emri});
}

inline std::string para(long double cent) {
    std::ostringstream s;
    s << std::fixed << std::setprecision(2) << cent / 100 << " EUR";
    return s.str();
}
inline bool vlere(long long cent) { return cent >= 0 && cent <= KUFI; }
inline long long rezervuar(const Profil& p) {
    long long cent = 0;
    for (const auto& g : p.synime) cent += g.kursyer;
    return cent;
}
inline long long hapesira(const Profil& p) { return KUFI - p.bilanci - rezervuar(p); }

inline std::string muaji(int paraSot = 0) {
    std::time_t koha = std::time(nullptr);
    auto data = *std::localtime(&koha);
    data.tm_mday = 1;
    data.tm_mon -= paraSot;
    data.tm_isdst = -1;
    std::mktime(&data);
    std::ostringstream s;
    s << std::put_time(&data, "%Y-%m");
    return s.str();
}
inline bool muajValid(const std::string& m) {
    return m.size() == 7 && m[4] == '-' && m.substr(0,4).find_first_not_of("0123456789") == m.npos &&
           m.substr(5).find_first_not_of("0123456789") == m.npos && m.substr(5) >= "01" && m.substr(5) <= "12";
}
inline Buxhet plani(const Profil& p, const std::string& m) {
    auto it = p.buxhete.find(m);
    return it == p.buxhete.end() ? Buxhet{} : it->second;
}
struct Mujor {
    long long hyrje = 0, shpenzim = 0, kursime = 0;
    std::array<long long,8> kategori{};
};
inline Mujor permbledh(const Profil& p, const std::string& muaj) {
    Mujor m;
    for (const auto& l : p.historia) {
        if (l.data.compare(0, muaj.size(), muaj) != 0) continue;
        if (l.lloji == "Depozite" || l.lloji == "Pranuar") m.hyrje += l.cent;
        if (l.lloji == "Rezervim") m.kursime += l.cent;
        if (l.lloji == "Clirim") m.kursime -= l.cent;
        if (l.lloji != "Shpenzim") continue;
        m.shpenzim += l.cent;
        for (int i = 0; i < 8; ++i)
            if (kategorite[i] == l.pershkrim) m.kategori[i] += l.cent;
    }
    return m;
}
inline long long pagesaDitore(const Profil& p, const std::string& dita) {
    long long cent = 0;
    for (const auto& l : p.historia)
        if (l.kartele && l.data.substr(0,10) == dita) cent += l.cent;
    return cent;
}
inline std::string gabimKartele(const Profil& p, long long cent) {
    if (p.ngrire) return "Kartela eshte e ngrire.";
    if (p.limitDitor && cent > p.limitDitor - pagesaDitore(p,tani().substr(0,10)))
        return "Tejkalohet limiti ditor i karteles.";
    return "";
}
inline int niveli(long long cent, long long limit) {
    if (!limit) return 0;
    if (cent >= limit) return 3;
    if (cent * 100 >= limit * 80) return 2;
    return cent * 100 >= limit * 50 ? 1 : 0;
}
inline double perqind(long long v, long long baze) { return baze ? 100.0*v/baze : 0; }
inline std::string shiriti(long long v, long long baze, int gjeresi = 18) {
    std::string s = "[";
    int mbushur = int(std::clamp(perqind(v,baze),0.0,100.0)*gjeresi/100);
    for (int i = 0; i < gjeresi; ++i) s += i < mbushur ? '#' : '-';
    return s + "]";
}
inline void euro(long double cent) { std::cout << para(cent); }

// Leximi shifer pas shifre e kthen saktesisht 25.50 ne 2550 cent.
inline long long lexoCent(const std::string& s) {
    if (s.empty() || s[0] < '0' || s[0] > '9') return -1;
    long long vlera = 0;
    int dhjetore = -1;
    for (char c : s) {
        if (c == '.' && dhjetore == -1) { dhjetore = 0; continue; }
        if (c < '0' || c > '9' || dhjetore == 2) return -1;
        vlera = vlera * 10 + (c - '0');
        if (vlera > KUFI) return -1;
        if (dhjetore >= 0) ++dhjetore;
    }
    if (dhjetore == 0) return -1;
    if (dhjetore == -1) vlera *= 100;
    if (dhjetore == 1) vlera *= 10;
    return vlera > 0 && vlera <= KUFI ? vlera : -1;
}

inline long long total(const Profil& p, const std::string& lloj) {
    long long shuma = 0;
    for (const auto& l : p.historia)
        if (l.lloji == lloj) shuma += l.cent;
    return shuma;
}
