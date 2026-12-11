# PrimeDiscovery — Yol Haritası ve Komut Listesi

Bu belge, Windows 64-bit üzerinde C++20, CMake, Ninja ve GMP kullanarak küçük Mersenne asallarından başlayıp doğrulanabilir bir asal keşif motoru geliştirme planıdır. İlk hedef rekor aramasına atlamak değil; matematiksel doğruluğu küçük örneklerde kanıtlayıp performansı ölçerek ilerlemektir.

## Hedef ve matematiksel yaklaşım

İlk araştırma alanımız Mersenne sayılarıdır:

\[
M_p = 2^p - 1
\]

Bir Mersenne sayısı asal ise üssü `p` de asal olmak zorundadır. Asallık testi olarak Mersenne sayıları için Lucas–Lehmer (LL) testi kullanılacaktır. Test, `p > 2` için `s₀ = 4` ve `sᵢ₊₁ = sᵢ² − 2 (mod Mₚ)` bağıntısını `p−2` kez uygular; son değer sıfırsa `Mₚ` asaldır.

Basamak sayısı `⌊p·log₁₀(2)⌋ + 1` ile hesaplanır. 100 milyon basamak ölçeği için gereken en küçük asal üs yaklaşık `p = 332.192.831`'dir. Bu, yalnızca ölçek hedefini gösterir; tek bilgisayardaki uygulanabilirlik ancak gerçek benchmark ile anlaşılır.

## Teknik seçimler ve modüller

- **Dil/standart:** C++20
- **Derleme:** CMake + Ninja
- **Büyük tam sayılar:** MSYS2 UCRT64 üzerinden GMP
- **Platform:** Windows 64-bit (UCRT64 araç zinciri)
- **Ana bileşenler:** `BigIntEngine`, asal üs üreticisi ve aday filtresi, Mersenne sayı yardımcıları, Lucas–Lehmer motoru, arama denetleyicisi, checkpoint/kayıt katmanı ve bağımsız doğrulama katmanı.

GMP, başlangıçta güvenilir büyük sayı aritmetiği sağlar; `BigIntEngine` bu aritmetiği uygulamanın geri kalanından ayıran ince bir C++ arayüzü olacaktır. Böylece kendi çarpma/FFT algoritmalarımızı erken aşamada yazmadan doğruluğa odaklanabiliriz.

## Geliştirme fazları ve komut listesi

### Faz 1 — Ortam ve temel matematik

**Amaç:** Tek komutla derlenebilen ve küçük aritmetik örneklerini doğru hesaplayan bir C++ projesi kurmak.

1. **Komut 1:** Windows 64-bit için MSYS2 UCRT64, C++20 derleyicisi, CMake, Ninja ve GMP kur.
2. **Komut 2:** `PrimeDiscovery` klasör yapısını, CMake yapılandırmasını ve ilk çalıştırılabilir hedefi oluştur.
3. **Komut 3:** GMP kullanan `BigIntEngine` sınıfını uygula.
4. **Komut 4:** Büyük tam sayılarda toplama, çıkarma, çarpma, karşılaştırma ve modüler indirgeme işlemlerini küçük bilinen sonuçlarla doğrula.

### Faz 2 — Asal sayı algoritmaları

**Amaç:** Algoritmaları bilinen küçük örneklerle doğrulamak.

5. **Komut 5:** Küçük sayılar için asal üs denetimi ve genel aday ön eleme işlevlerini ekle.
6. **Komut 6:** `Mₚ = 2^p − 1` üretimi/temsili için Mersenne yardımcılarını geliştir.
7. **Komut 7:** GMP aritmetiği üzerinde Lucas–Lehmer testini uygula.
8. **Komut 8:** Bilinen Mersenne asalları ve bileşikleriyle otomatik doğrulama örnekleri oluştur.

### Faz 3 — Keşif motoru

**Amaç:** Asal üs adaylarını sıralı biçimde işleyip sonuçları kaydedebilmek.

9. **Komut 9:** Belirlenen aralıktaki asal üs adaylarını üret.
10. **Komut 10:** Test edilen adayları, durumlarını ve zaman damgalarını kalıcı olarak kaydet.
11. **Komut 11:** Adayları filtrele ve LL testini kontrollü biçimde çalıştır.
12. **Komut 12:** Bulunan sonuçları üs, test yöntemi, süre ve doğrulama bilgisiyle dosyaya yaz.

### Faz 4 — Performans ve güvenilir çalışma

**Amaç:** Ölçülebilir ve kesintiden sonra devam edebilir bir arama süreci oluşturmak.

13. **Komut 13:** İşlem süresi, bellek kullanımı ve iterasyon hızını ölçen benchmark/telemetri ekle.
14. **Komut 14:** Bağımsız görevler için çok çekirdekli çalışma desteği ekle; her sonuç için tekrarlanabilir kayıt tut.
15. **Komut 15:** Güvenli checkpoint yazma, başlangıçta checkpoint doğrulama ve kaldığı yerden devam etme sistemi ekle.
16. **Komut 16:** Aday sonuçlarını bağımsız bir uygulama veya ikinci uygulama yolu ile doğrula; kanıt ve çalışma kayıtlarını sakla.

## Küçük Mersenne örnekleri

| Üs `p` | `Mₚ = 2^p − 1` | Sonuç |
|---:|---:|---|
| 2 | 3 | Asal |
| 3 | 7 | Asal |
| 5 | 31 | Asal |
| 7 | 127 | Asal |
| 11 | 2.047 | Bileşik (`23 × 89`) |
| 13 | 8.191 | Asal |
| 17 | 131.071 | Asal |
| 19 | 524.287 | Asal |

Bu örnekler, hem asal hem bileşik sonuçları kontrol ederek üs ön koşulunun önemini gösterir. Üs 11 asal olduğu halde `M₁₁` bileşiktir.

## İlk kurulum komutları

### 1. MSYS2 UCRT64 araçlarını kur

MSYS2'yi resmi kurulumuyla yükledikten sonra **MSYS2 UCRT64** terminalini aç ve paket veritabanını güncelle:

```bash
pacman -Syu
```

Gerekirse terminali kapatıp yeniden aç ve güncellemeyi tamamla. Ardından araçları yükle:

```bash
pacman -S --needed \
  base-devel \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-gmp \
  mingw-w64-ucrt-x86_64-pkgconf
```

Kurulumun doğru terminalde olduğunu denetle:

```bash
g++ --version
cmake --version
ninja --version
pkg-config --modversion gmp
```

Derleme ve çalıştırma komutları UCRT64 terminalinde yürütülmelidir; MSYS, MinGW 32-bit veya farklı bir GCC kurulumunun paketleriyle karıştırma.

### 2. Proje klasörünü oluştur

```bash
mkdir -p ~/PrimeDiscovery/src ~/PrimeDiscovery/include/primediscovery ~/PrimeDiscovery/tests
cd ~/PrimeDiscovery
```

Önerilen başlangıç düzeni:

```text
PrimeDiscovery/
├── CMakeLists.txt
├── include/primediscovery/
├── src/
└── tests/
```

### 3. Sonraki yapılandırma/derleme akışı

İlk `CMakeLists.txt` ve kaynak dosyaları eklendikten sonra:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Bu yol haritası, her komutun çıktısı kontrol edilerek sırayla uygulanmak üzere hazırlanmıştır. İlk kilometre taşı, bilinen küçük Mersenne sayılarında doğru sonuç veren ve tekrarlanabilir biçimde derlenen bir LL test uygulamasıdır.
