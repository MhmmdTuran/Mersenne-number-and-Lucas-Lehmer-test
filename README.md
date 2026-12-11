# Bu programın geliştirmesinde büyük oranla Codex kullanılmıştır.
# Doğruluk için test edilmesi önerilir.

# PrimeDiscovery

PrimeDiscovery, C++20 ile geliştirilen ve Mersenne sayıları üzerinde çalışan bir asal sayı araştırma prototipidir. Proje küçük, bilinen örneklerden başlayarak Mersenne sayısı üretimini ve Lucas–Lehmer asallık sınamasını öğrenmek ve geliştirmek amacıyla hazırlanmıştır.

> **Durum:** Uygulama, girilen üs için tek bir Mersenne sayısını sınar. Otomatik asal arama, geniş aday taraması veya rekor büyüklüklerinde verimli çalışma henüz uygulanmamıştır.

## Mersenne sayısı ve Lucas–Lehmer testi

Mersenne sayıları şu biçimdedir:

\[
M_p = 2^p - 1
\]

`M_p` asal olacaksa `p` üssü de asal olmalıdır. Program önce üssü asal olup olmadığına göre kontrol eder. Üs asal değilse Lucas–Lehmer sınamasını çalıştırmadan sayının bileşik olduğunu bildirir.

Asal `p > 2` için Lucas–Lehmer dizisi `s₀ = 4` ile başlar ve `p−2` kez şu adımı uygular:

\[
s_{i+1} = s_i^2 - 2 \pmod{M_p}
\]

Son kalıntı sıfırsa `M_p` asaldır; değilse bileşiktir. `p = 2` özel olarak ele alınır ve `M₂ = 3` asal kabul edilir.

## Şu anki özellikler

- GMP (`mpz_class`) ile büyük tam sayı aritmetiği.
- Girilen pozitif `p` için `M_p = 2^p−1` adayının basamak sayısını hesaplama. Sayının tamamı ekrana yazdırılmaz.
- Basamak sayısını Türkçe sözcüklerle, terminal uyumluluğu için ASCII karakterlerle gösterme.
- Üs için kesin asal denetimi (2'den kareköküne kadar deneme bölmesi).
- Asal üslerde Lucas–Lehmer testi.
- Test sırasında tamamlanan iterasyon, yüzde, geçen süre ve yaklaşık kalan süreyi gösterme.
- Mersenne yapısından yararlanan mod indirgeme: `2^p ≡ 1 (mod 2^p−1)` özdeşliğiyle kareyi `2^p` sınırında alt ve üst parçalara ayırıp toplama.
- CMake ve Ninja ile derleme.

Bilinen küçük örnekler elle çalıştırılarak kontrol edilmiştir: `p = 2, 3, 5, 7, 13, 17, 19` için sonuç asal; `p = 11` için bileşiktir.

## Kullanılan araçlar

- Windows 64-bit
- MSYS2 UCRT64
- GCC / G++ (C++20)
- CMake
- Ninja
- GMP ve GMP C++ arayüzü (`gmp`, `gmpxx`)
- İsteğe bağlı: VS Code ve Microsoft C/C++ ile CMake Tools eklentileri

## Kurulum

MSYS2 UCRT64 terminalinde gereken paketler:

```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-gmp
```

MSYS2'nin varsayılan kurulum klasörü `C:\msys64` ise UCRT64 araçlarının dizini:

```text
C:\msys64\ucrt64\bin
```

PowerShell'de bu klasör PATH'e ekli değilse, aşağıdaki oturumluk ayarı kullanabilirsiniz:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
```

## Derleme

PowerShell terminalinde proje kök klasörüne (`C:\Users\Muhammed\Desktop\asal`) geçin. MSYS2 derleyicisinin geçici dosya oluşturabilmesi için proje içinde `.tmp` klasörü kullanın:

```powershell
New-Item -ItemType Directory -Force .tmp | Out-Null
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
$env:TMP = "$PWD\.tmp"
$env:TEMP = "$PWD\.tmp"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

`C:\msys64` farklı bir konuma kurulduysa PATH satırındaki yolu kendi kurulumunuza göre değiştirin. CMake'in `build` klasörünü daha önce farklı bir derleyiciyle yapılandırdıysanız, ayrı bir build klasörü kullanın veya CMake önbelleğini temizleyip yeniden yapılandırın.

## Çalıştırma

Proje kök klasöründeyken:

```powershell
.\build\prime_discovery.exe
```

Program pozitif bir `p` üssü ister. Örnek:

```text
Mersenne ussu p degerini girin (p > 0): 13
PrimeDiscovery v0.3.0
Asallik adayi: M_13 = 2^13 - 1
Basamak sayisi: dort haneli.
Lucas-Lehmer sonucu: ASAL
```

Başka örnekler:

- `p = 11`: `M₁₁ = 2047`, sonuç `BILESIK`.
- `p = 13`: `M₁₃ = 8191`, sonuç `ASAL`.
- `p = 9`: üs asal olmadığı için Lucas–Lehmer çalışmaz ve sonuç `BILESIK` olur.

## İlerleme ve süre tahmini

Lucas–Lehmer testi toplam `p−2` iterasyon yapar. Uygulama yaklaşık saniyede bir ilerleme bilgisi verir. İlk 100 iterasyon tamamlanana kadar kalan süreyi `hesaplaniyor` olarak gösterir; sonrasında o ana kadarki ortalama hıza göre tahmin üretir.

Bu süre **garanti edilen üst sınır değildir**. Her iterasyonun süresi, büyük tam sayıların boyutuna ve işlemcinin o anki yüküne bağlıdır; dolayısıyla kalan süre tahmini çalışma boyunca değişebilir.

## Kaynak kodu düzeni

```text
PrimeDiscovery/
├── CMakeLists.txt
├── include/primediscovery/
│   ├── big_int_engine.hpp
│   └── mersenne_primality.hpp
├── src/
│   ├── big_int_engine.cpp
│   ├── main.cpp
│   └── mersenne_primality.cpp
└── README.md
```

- `BigIntEngine`: GMP büyük tam sayı türünü ve temel işlemleri sarar; Mersenne sayısını üretir.
- `MersennePrimality`: üs asallığını ve Lucas–Lehmer iterasyonlarını yürütür.
- `main.cpp`: kullanıcı girdisini, basamak sayısını, ilerleme bilgisini ve sonucu yönetir.

## Performans notu

İlk uygulamada her iterasyonda genel mod alma kullanılıyordu. Sonraki sürümde Mersenne özdeşliğine dayalı indirgeme eklendi. `p = 46021` için yapılan yerel ölçümlerde ilk yaklaşım yaklaşık 12,9 saniye, özel indirgeme yaklaşık 3–3,5 saniye sürdü. Bu tek makinede alınmış yaklaşık bir benchmark'tır; sonuçlar işlemci yüküne ve derleme ortamına göre değişir.

Elle yazılmış limb düzeyindeki başka bir indirgeme denemesi daha hızlı çıkmadığı için ana sürüme alınmadı. Büyük ölçeklerde önemli hız artışı için Mersenne sayılarına özel FFT/NTT tabanlı kare alma ve indirgeme gerekir. Mevcut GMP tabanlı prototip, yüz milyonlarca basamaklı arama için optimize edilmemiştir.

## Henüz uygulanmayanlar

- Otomatik asal üs adayı üretimi ve aralık taraması.
- Küçük çarpan taraması, `P−1` veya diğer aday eleme aşamaları.
- Özel FFT/NTT Mersenne aritmetiği ve GPU desteği.
- Çoklu adayları paralel çalıştırma.
- Checkpoint ve kaldığı yerden devam etme.
- Sonucu bağımsız yazılım/donanımda doğrulama ve kanıt dosyası.
- Otomatik test/benchmark altyapısı.

Bu nedenle program şu anda küçük ve orta büyüklükteki örnekleri öğrenmek, sınamak ve performans iyileştirmelerini ölçmek için bir başlangıç prototipidir; rekor arama yazılımı değildir.
