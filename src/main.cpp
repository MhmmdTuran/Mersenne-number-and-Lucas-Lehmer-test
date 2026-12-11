#include "primediscovery/mersenne_primality.hpp"

#include <array>
#include <chrono>
#include <cmath>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {

std::string under_one_thousand(unsigned int value) {
    static constexpr std::array<const char*, 10> ones{
        "sifir", "bir", "iki", "uc", "dort", "bes", "alti", "yedi", "sekiz", "dokuz"};
    static constexpr std::array<const char*, 10> tens{
        "", "on", "yirmi", "otuz", "kirk", "elli", "altmis", "yetmis", "seksen", "doksan"};

    std::string words;
    const unsigned int hundreds = value / 100;
    value %= 100;

    if (hundreds != 0) {
        words = (hundreds == 1 ? "yuz" : std::string(ones[hundreds]) + " yuz");
    }
    if (value >= 10) {
        if (!words.empty()) words += ' ';
        words += tens[value / 10];
        value %= 10;
    }
    if (value != 0) {
        if (!words.empty()) words += ' ';
        words += ones[value];
    }
    return words;
}

std::string number_to_turkish_words(unsigned long long value) {
    static constexpr std::array<const char*, 7> scales{
        "", "bin", "milyon", "milyar", "trilyon", "katrilyon", "kentilyon"};

    if (value == 0) return "sifir";

    std::string result;
    std::size_t scale_index = 0;
    while (value != 0 && scale_index < scales.size()) {
        const unsigned int group = static_cast<unsigned int>(value % 1000);
        if (group != 0) {
            std::string group_words;
            if (!(scale_index == 1 && group == 1)) {
                group_words = under_one_thousand(group);
            }
            if (scale_index != 0) {
                if (!group_words.empty()) group_words += ' ';
                group_words += scales[scale_index];
            }
            if (!result.empty()) result = group_words + " " + result;
            else result = group_words;
        }
        value /= 1000;
        ++scale_index;
    }
    return result;
}

}  // namespace

int main() {
    using primediscovery::MersennePrimality;

    std::cout << "Mersenne ussu p degerini girin (p > 0): ";

    std::string input;
    if (!(std::cin >> input)) {
        std::cerr << "Hata: Us degeri okunamadi.\n";
        return 1;
    }

    try {
        std::size_t parsed_characters = 0;
        const auto parsed = std::stoull(input, &parsed_characters);
        if (parsed_characters != input.size() || parsed == 0 ||
            parsed > std::numeric_limits<unsigned long>::max()) {
            std::cerr << "Hata: p, 1 ile "
                      << std::numeric_limits<unsigned long>::max()
                      << " arasinda bir tam sayi olmali.\n";
            return 1;
        }

        const auto exponent = static_cast<unsigned long>(parsed);
        const auto digit_count = static_cast<unsigned long long>(
            std::floor(static_cast<long double>(exponent) * std::log10(2.0L))) + 1;

        std::cout << "PrimeDiscovery v0.3.0\n"
                  << "Asallik adayi: M_" << exponent << " = 2^" << exponent << " - 1\n"
                  << "Basamak sayisi: " << number_to_turkish_words(digit_count)
                  << " haneli.\n";

        if (!MersennePrimality::is_prime_exponent(exponent)) {
            std::cout << "Sonuc: BILESIK (p ussu asal degil; LL testi uygulanmadi).\n";
        } else {
            const auto progress = [](unsigned long completed, unsigned long total,
                                     double elapsed_seconds) {
                const double percent = 100.0 * static_cast<double>(completed) /
                                       static_cast<double>(total);
                std::cout << "\rLucas-Lehmer ilerleme: " << std::fixed << std::setprecision(8)
                          << percent << "% | iterasyon: " << completed << "/" << total
                          << " | gecen: " << std::setprecision(1) << elapsed_seconds << " sn";
                if (completed < 100) {
                    std::cout << " | tahmini kalan: hesaplaniyor   ";
                } else {
                    const double estimated_remaining =
                        elapsed_seconds * static_cast<double>(total - completed) /
                        static_cast<double>(completed);
                    std::cout << " | tahmini kalan: " << estimated_remaining << " sn   ";
                }
                std::cout << std::flush;
            };
            const bool is_prime = MersennePrimality::is_mersenne_prime(exponent, progress);
            std::cout << '\n';
            std::cout << "Lucas-Lehmer sonucu: "
                      << (is_prime ? "ASAL" : "BILESIK") << '\n';
        }
    } catch (const std::exception&) {
        std::cerr << "Hata: Lutfen yalnizca pozitif bir tam sayi girin.\n";
        return 1;
    }

    return 0;
}
