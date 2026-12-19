#pragma once
#include "User.h"
#include <filesystem>
#include <fstream>

// Nje kopje e plote shkruhet para se skedari "aktiv.txt" te kaloje te kopja e re.
class Storage {
    std::filesystem::path baze;
    int aktiv = -1;
    HANDLE kyci = INVALID_HANDLE_VALUE;
    std::filesystem::path dosja(int nr) const { return nr == 0 ? baze : baze / "kopje"; }

    template<class F>
    void lexo(const char* emri, F prano) const {
        std::ifstream in(dosja(aktiv) / emri);
        std::string rresht;
        if (!in) throw std::runtime_error("Mungon skedari " + std::string(emri));
        while (std::getline(in, rresht)) {
            std::istringstream s(rresht);
            if (!prano(s) || !(s >> std::ws).eof())
                throw std::runtime_error("Rresht i pavlefshem te " + std::string(emri));
        }
        if (!in.eof()) throw std::runtime_error("Leximi deshtoi.");
    }
public:
    explicit Storage(std::filesystem::path vend = "data") : baze(vend) {
        std::filesystem::create_directories(baze);
        kyci = CreateFileW((baze / "sesioni.lock").c_str(), GENERIC_WRITE, 0, nullptr,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (kyci == INVALID_HANDLE_VALUE)
            throw std::runtime_error("Dosja e te dhenave eshte e zene ose e paarritshme.");
    }
    ~Storage() { CloseHandle(kyci); }
    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

    void ngarko(User& u) {
        if (!std::filesystem::exists(baze / "aktiv.txt")) {
            if (std::filesystem::exists(baze / "users.txt"))
                throw std::runtime_error("Mungon treguesi i kopjes aktive. Kontrollo dosjen data.");
            return;
        }
        std::ifstream tregues(baze / "aktiv.txt");
        if (!(tregues >> aktiv) || (aktiv != 0 && aktiv != 1))
            throw std::runtime_error("Tregues i pavlefshem i kopjes aktive.");
        int version = 1;
        if (!(tregues >> std::ws).eof() &&
            (!(tregues >> version) || version != 2 || !(tregues >> std::ws).eof()))
            throw std::runtime_error("Version i panjohur i te dhenave.");
        User kopje;
        lexo("users.txt", [&](std::istream& s) {
            Profil p;
            if (!(s >> p.id >> std::quoted(p.emri) >> p.kripe >> p.verifikues >> p.bilanci
                    >> p.gabime >> p.bllokuarDeri)) return false;
            const std::string hex = "0123456789abcdef";
            return p.kripe.size() == 32 && p.verifikues.size() == 64 &&
                p.kripe.find_first_not_of(hex) == std::string::npos &&
                p.verifikues.find_first_not_of(hex) == std::string::npos &&
                p.gabime >= 0 && p.gabime < 3 && p.bllokuarDeri >= 0 &&
                p.bilanci >= 0 && p.bilanci <= KUFI && kopje.shto(p);
        });
        auto pronari = [&](int id) -> Profil* {
            if (id < 1 || id > kopje.madhesia()) return nullptr;
            return kopje.gjej(kopje.profili(id - 1).emri);
        };
        long long bilanc[MAX_USERS]{}, rezerve[MAX_USERS]{};
        lexo("transactions.txt", [&](std::istream& s) {
            int id;
            Levizje l;
            if (!(s >> id >> l.id >> std::quoted(l.data) >> l.lloji >> l.cent >> std::quoted(l.pershkrim)))
                return false;
            if (version == 2 && !(s >> std::quoted(l.pronari) >> l.kartele)) return false;
            Profil* p = pronari(id);
            if (!p || l.id != int(p->historia.size()) + 1 || l.cent <= 0 || l.cent > KUFI ||
                l.data.size() != 19) return false;
            if (l.kartele && l.lloji != "Shpenzim") return false;
            if (l.lloji == "Rezervim") { bilanc[id-1] -= l.cent; rezerve[id-1] += l.cent; }
            else if (l.lloji == "Clirim") { bilanc[id-1] += l.cent; rezerve[id-1] -= l.cent; }
            else if (l.lloji == "Depozite" || l.lloji == "Pranuar") bilanc[id-1] += l.cent;
            else if (l.lloji == "Shpenzim" || l.lloji == "Terheqje" || l.lloji == "Derguar")
                bilanc[id-1] -= l.cent;
            else return false;
            p->historia.push_back(l);
            return bilanc[id-1] >= 0 && vlere(rezerve[id-1]) && bilanc[id-1] <= KUFI - rezerve[id-1];
        });
        int synime = 0;
        lexo("savings.txt", [&](std::istream& s) {
            int id;
            long long cent;
            if (!(s >> id >> cent) || id != ++synime || !pronari(id) || cent < 0 || cent > KUFI)
                return false;
            Profil& p = *pronari(id);
            p.synimi = cent;
            if (version == 1) return true;
            if (!(s >> p.ngrire >> p.limitDitor) || !vlere(p.limitDitor)) return false;
            // Rekordet pas statusit te karteles kane nje shenje per llojin e tyre.
            while (!(s >> std::ws).eof()) {
                char lloj;
                if (!(s >> lloj)) return false;
                if (lloj == 'B') {
                    std::string m;
                    Buxhet b;
                    if (!(s >> m >> b.total) || !muajValid(m) || !vlere(b.total)) return false;
                    for (auto& v : b.limite) if (!(s >> v) || !vlere(v)) return false;
                    if (!p.buxhete.emplace(m,b).second) return false;
                } else if (lloj == 'S') {
                    Synim g;
                    if (!(s >> std::quoted(g.emri) >> g.objektivi >> g.kursyer) || g.emri.empty() ||
                        !vlere(g.objektivi) || !g.objektivi || g.kursyer < 0 || g.kursyer > g.objektivi ||
                        g.kursyer > KUFI - rezervuar(p)) return false;
                    p.synime.push_back(g);
                } else if (lloj == 'N') {
                    Njoftim n;
                    if (!(s >> std::quoted(n.tekst) >> n.lexuar)) return false;
                    p.njoftime.push_back(n);
                } else return false;
            }
            if (rezervuar(p) != rezerve[id-1]) return false;
            return true;
        });
        if (synime != kopje.madhesia()) throw std::runtime_error("Mungojne synimet.");
        for (int i = 0; i < kopje.madhesia(); ++i)
            if (bilanc[i] != kopje.profili(i).bilanci)
                throw std::runtime_error("Bilanci nuk perputhet me historikun.");
        u = std::move(kopje);
    }

    void ruaj(const User& u) {
        int nr = aktiv == 1 ? 0 : 1;
        auto vend = dosja(nr);
        std::filesystem::create_directories(vend);
        std::ofstream perd(vend / "users.txt"), lev(vend / "transactions.txt"), syn(vend / "savings.txt");
        for (int i = 0; i < u.madhesia(); ++i) {
            const auto& p = u.profili(i);
            perd << p.id << ' ' << std::quoted(p.emri) << ' ' << p.kripe << ' ' << p.verifikues
                 << ' ' << p.bilanci << ' ' << p.gabime << ' ' << p.bllokuarDeri << '\n';
            syn << p.id << ' ' << p.synimi << ' ' << p.ngrire << ' ' << p.limitDitor;
            for (const auto& [m,b] : p.buxhete) {
                syn << " B " << m << ' ' << b.total;
                for (long long cent : b.limite) syn << ' ' << cent;
            }
            for (const auto& g : p.synime)
                syn << " S " << std::quoted(g.emri) << ' ' << g.objektivi << ' ' << g.kursyer;
            for (const auto& n : p.njoftime)
                syn << " N " << std::quoted(n.tekst) << ' ' << n.lexuar;
            syn << '\n';
            for (const auto& l : p.historia)
                lev << p.id << ' ' << l.id << ' ' << std::quoted(l.data) << ' ' << l.lloji
                    << ' ' << l.cent << ' ' << std::quoted(l.pershkrim) << ' ' << std::quoted(l.pronari) << ' ' << l.kartele << '\n';
        }
        perd.close(); lev.close(); syn.close();
        std::ofstream trg(baze / "aktiv.tmp");
        trg << nr << " 2\n";
        trg.close();
        if (!perd || !lev || !syn || !trg || !MoveFileExW((baze / "aktiv.tmp").c_str(),
            (baze / "aktiv.txt").c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            throw std::runtime_error("Ruajtja deshtoi. Veprimi nuk u konfirmua.");
        aktiv = nr;
    }
};
