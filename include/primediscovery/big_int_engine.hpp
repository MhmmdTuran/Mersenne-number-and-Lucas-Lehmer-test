#pragma once

#include <gmpxx.h>

#include <string>

namespace primediscovery {

// İnce GMP sarmalayıcısı: uygulamanın diğer bölümleri GMP ayrıntılarına
// doğrudan bağımlı kalmadan büyük tam sayılarla çalışabilir.
class BigIntEngine {
public:
    using Integer = mpz_class;

    [[nodiscard]] static Integer from_decimal(const std::string& value);
    [[nodiscard]] static Integer add(const Integer& lhs, const Integer& rhs);
    [[nodiscard]] static Integer subtract(const Integer& lhs, const Integer& rhs);
    [[nodiscard]] static Integer multiply(const Integer& lhs, const Integer& rhs);
    [[nodiscard]] static Integer modulo(const Integer& value, const Integer& modulus);
    [[nodiscard]] static Integer mersenne_number(unsigned long exponent);
    [[nodiscard]] static std::string to_decimal(const Integer& value);
};

}  // namespace primediscovery
