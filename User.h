#pragma once
#include "Data.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#include <array>
#include <stdexcept>

// Windows gjeneron kripen dhe llogarit verifikuesin PBKDF2-HMAC-SHA256.
inline std::string hexPin(const unsigned char* bytes, int n) {
    std::ostringstream out;
    for (int i = 0; i < n; ++i)
        out << std::hex << std::setw(2) << std::setfill('0') << int(bytes[i]);
    return out.str();
}
inline std::string gjurme(const std::string& pin, const std::string& kripe) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr,
                                    BCRYPT_ALG_HANDLE_HMAC_FLAG) < 0)
        throw std::runtime_error("Verifikimi i PIN-it nuk eshte i disponueshem.");
    unsigned char rezultat[32];
    auto status = BCryptDeriveKeyPBKDF2(alg, (PUCHAR)pin.data(), ULONG(pin.size()),
        (PUCHAR)kripe.data(), ULONG(kripe.size()), 600000, rezultat, sizeof rezultat, 0);
    BCryptCloseAlgorithmProvider(alg, 0);
    if (status < 0) throw std::runtime_error("Deshtoi llogaritja e verifikuesit.");
    return hexPin(rezultat, sizeof rezultat);
}

class User {
    std::array<Profil, MAX_USERS> lista{};
    int numri = 0;

    void vendosPin(Profil& p, const std::string& pin) {
        unsigned char bytes[16];
        if (BCryptGenRandom(nullptr, bytes, sizeof bytes, BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0)
            throw std::runtime_error("Deshtoi krijimi i kripes.");
        auto kripe = hexPin(bytes, sizeof bytes);
        p.verifikues = gjurme(pin, kripe);
        p.kripe = kripe;
    }
public:
    int madhesia() const { return numri; }
    const Profil& profili(int i) const { return lista.at(i); }
    static bool pinValid(const std::string& s) {
        return s.size() == 4 && s.find_first_not_of("0123456789") == std::string::npos;
    }
    static bool emerValid(const std::string& s) {
        if (s.empty() || s.size() > 32 || s.front() == ' ' || s.back() == ' ') return false;
        for (unsigned char c : s)
            if (c < 32 || c == 127) return false;
        return true;
    }
    Profil* gjej(const std::string& emri) {
        for (int i = 0; i < numri; ++i)
            if (lista[i].emri == emri) return &lista[i];
        return nullptr;
    }
    bool riemerto(Profil& p, const std::string& emer) {
        if (!emerValid(emer) || gjej(emer)) return false;
        p.emri = emer;
        return true;
    }
    bool shto(const Profil& p) {
        if (numri == MAX_USERS || p.id != numri + 1 || !emerValid(p.emri) || gjej(p.emri))
            return false;
        lista[numri++] = p;
        return true;
    }
    bool regjistro(const std::string& emri, const std::string& pin) {
        if (numri == MAX_USERS || !emerValid(emri) || gjej(emri) || !pinValid(pin)) return false;
        Profil p;
        p.id = numri + 1;
        p.emri = emri;
        vendosPin(p, pin);
        return shto(p);
    }
    Profil* kycu(const std::string& emri, const std::string& pin) {
        Profil* p = gjej(emri);
        auto koha = std::time(nullptr);
        if (!p || koha < p->bllokuarDeri) return nullptr;
        if (pinValid(pin) && gjurme(pin, p->kripe) == p->verifikues) {
            p->gabime = 0;
            p->bllokuarDeri = 0;
            return p;
        }
        if (++p->gabime == 3) {
            p->bllokuarDeri = koha + 60;
            p->gabime = 0;
        }
        return nullptr;
    }
    bool ndryshoPin(Profil& p, const std::string& vjeter, const std::string& ri,
                    const std::string& konfirmimi) {
        if (!pinValid(ri) || ri != konfirmimi || !kycu(p.emri, vjeter)) return false;
        vendosPin(p, ri);
        return true;
    }
};
