#include "primediscovery/mersenne_primality.hpp"

#include "primediscovery/big_int_engine.hpp"

#include <gmpxx.h>

#include <chrono>

namespace primediscovery {

bool MersennePrimality::is_prime_exponent(unsigned long exponent) {
    if (exponent < 2) {
        return false;
    }
    if (exponent == 2) {
        return true;
    }
    if (exponent % 2 == 0) {
        return false;
    }

    // divisor <= exponent / divisor biçimi, divisor*divisor taşmasını önler.
    for (unsigned long divisor = 3; divisor <= exponent / divisor; divisor += 2) {
        if (exponent % divisor == 0) {
            return false;
        }
    }
    return true;
}

bool MersennePrimality::is_mersenne_prime(
    unsigned long exponent, const ProgressCallback& progress) {
    if (!is_prime_exponent(exponent)) {
        return false;
    }
    if (exponent == 2) {
        return true;  // M_2 = 3; LL bağıntısının özel başlangıç durumu.
    }

    const auto mersenne = BigIntEngine::mersenne_number(exponent);
    mpz_class residue = 4;
    mpz_class square;
    mpz_class low_part;
    mpz_class high_part;
    const unsigned long total_iterations = exponent - 2;
    const auto started_at = std::chrono::steady_clock::now();
    auto last_report_at = started_at;

    // p asal ve p > 2 iken LL testi p-2 iterasyondan sonra sıfır vermelidir.
    for (unsigned long iteration = 0; iteration < total_iterations; ++iteration) {
        // M = 2^p - 1 olduğundan 2^p == 1 (mod M); üst ve alt parçaları topla.
        mpz_mul(square.get_mpz_t(), residue.get_mpz_t(), residue.get_mpz_t());
        mpz_fdiv_r_2exp(low_part.get_mpz_t(), square.get_mpz_t(), exponent);
        mpz_fdiv_q_2exp(high_part.get_mpz_t(), square.get_mpz_t(), exponent);
        mpz_add(residue.get_mpz_t(), low_part.get_mpz_t(), high_part.get_mpz_t());
        mpz_sub_ui(residue.get_mpz_t(), residue.get_mpz_t(), 2);
        if (mpz_sgn(residue.get_mpz_t()) < 0) {
            mpz_add(residue.get_mpz_t(), residue.get_mpz_t(), mersenne.get_mpz_t());
        } else if (mpz_cmp(residue.get_mpz_t(), mersenne.get_mpz_t()) >= 0) {
            mpz_sub(residue.get_mpz_t(), residue.get_mpz_t(), mersenne.get_mpz_t());
        }

        const unsigned long completed = iteration + 1;
        const bool is_final_iteration = completed == total_iterations;
        if (progress) {
            const auto now = std::chrono::steady_clock::now();
            if (is_final_iteration || now - last_report_at >= std::chrono::seconds(1)) {
                const double elapsed_seconds =
                    std::chrono::duration<double>(now - started_at).count();
                progress(completed, total_iterations, elapsed_seconds);
                last_report_at = now;
            }
        }
    }

    return residue == 0;
}

}  // namespace primediscovery
