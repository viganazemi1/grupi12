#include "../User.h"
#include <cassert>
#include <random>
int main() {
    // Vlerat e proves krijohen per kete ekzekutim dhe nuk publikohen.
    std::string pin = "0" + std::to_string(100 + std::random_device{}() % 900);
    std::string ri = pin, tjeter = pin;
    ri.front() = '1';
    tjeter.front() = '2';
    User u;
    assert(!u.regjistro(" ", tjeter));
    assert(!u.regjistro("Vigan", "12x4"));
    assert(u.regjistro("Vigan", pin));
    assert(!u.regjistro("Vigan", tjeter));
    assert(u.regjistro("Arta", pin));
    Profil* p = u.kycu("Vigan", pin);
    assert(p && p->id != u.gjej("Arta")->id && p->kripe != u.gjej("Arta")->kripe);
    assert(!u.ndryshoPin(*p, pin, ri, tjeter));
    assert(u.ndryshoPin(*p, pin, ri, ri));
    for (int i = 0; i < 3; ++i) assert(!u.kycu("Vigan", pin));
    assert(!u.kycu("Vigan", ri));
    p->bllokuarDeri = time(nullptr) - 1; // Simulojme kalimin e nje minute.
    assert(u.kycu("Vigan", ri) && !p->gabime);
    assert(!u.riemerto(*p, "Arta") && u.riemerto(*p, "Vigan Demo"));
    assert(!u.gjej("Vigan") && u.gjej("Vigan Demo")->id == 1);
    std::cout << "OK - perdoruesit dhe PIN-i\n";
}
