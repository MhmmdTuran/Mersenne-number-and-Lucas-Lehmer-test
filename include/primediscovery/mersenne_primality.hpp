#pragma once

#include <functional>
#include <string>

namespace primediscovery {

class MersennePrimality {
public:
    using ProgressCallback =
        std::function<void(unsigned long completed, unsigned long total, double elapsed_seconds)>;

    // Trial division: p için bu sınırlar içinde kesin asal/bileşik sonucu verir.
    [[nodiscard]] static bool is_prime_exponent(unsigned long exponent);

    // Lucas–Lehmer testi. Üs asal değilse M_p'nin asal olamayacağı için false döner.
    [[nodiscard]] static bool is_mersenne_prime(
        unsigned long exponent, const ProgressCallback& progress = {});
};

}  // namespace primediscovery
