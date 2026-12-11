#include "primediscovery/big_int_engine.hpp"

#include <stdexcept>

namespace primediscovery {

BigIntEngine::Integer BigIntEngine::from_decimal(const std::string& value) {
    Integer result;
    if (result.set_str(value, 10) != 0) {
        throw std::invalid_argument("Geçersiz ondalık tam sayı: " + value);
    }
    return result;
}

BigIntEngine::Integer BigIntEngine::add(const Integer& lhs, const Integer& rhs) {
    return lhs + rhs;
}

BigIntEngine::Integer BigIntEngine::subtract(const Integer& lhs, const Integer& rhs) {
    return lhs - rhs;
}

BigIntEngine::Integer BigIntEngine::multiply(const Integer& lhs, const Integer& rhs) {
    return lhs * rhs;
}

BigIntEngine::Integer BigIntEngine::modulo(const Integer& value, const Integer& modulus) {
    if (modulus <= 0) {
        throw std::invalid_argument("Modül pozitif bir tam sayı olmalıdır.");
    }
    Integer result;
    mpz_mod(result.get_mpz_t(), value.get_mpz_t(), modulus.get_mpz_t());
    return result;
}

BigIntEngine::Integer BigIntEngine::mersenne_number(unsigned long exponent) {
    if (exponent == 0) {
        throw std::invalid_argument("Mersenne üssü sıfırdan büyük olmalıdır.");
    }

    Integer result;
    mpz_setbit(result.get_mpz_t(), exponent);  // result = 2^exponent
    result -= 1;
    return result;
}

std::string BigIntEngine::to_decimal(const Integer& value) {
    return value.get_str(10);
}

}  // namespace primediscovery
