# 4. Hafta – Timer/PWM, Kesme (INT0) ve ADC

Zeynep Sukas

## Tamamlanan Görevler

### Görev 1 – 1 Bit Sayısı
- C dili kullanılarak gerçekleştirildi.
- Bit düzeyinde AND (`&`) ve sağa kaydırma (`>>`) işlemleri kullanıldı.
- Program 11 değeri ile test edildi.
- Çıktı: `Number of 1 bits: 3`

### Görev 2 – PWM ile Nefes Alan LED
- Timer1, 8-bit Fast PWM modunda yapılandırıldı.
- LED, Arduino'nun D9 (OC1A) pinine bağlandı.
- PWM kontrolü register işlemleriyle gerçekleştirildi.
- OCR1A değeri 0 ile 255 arasında artırılıp azaltılarak LED'in parlaklığı değiştirildi.

### Görev 3 – Harici Kesme ve Acil Durdurma
- Buton, D2 (INT0) pinine bağlandı.
- Dahili pull-up direnci etkinleştirildi.
- INT0, düşen kenar tetiklemesi için yapılandırıldı.
- Kesme fonksiyonu yalnızca `estop` bayrağını 1 yapar.
- Ana program bayrağı algıladığında PWM durdurulur ve seri monitöre `E-STOP` yazdırılır.

### Görev 4 – ADC ve Potansiyometre
- Potansiyometre A0 analog girişine bağlandı.
- ADC register kullanılarak yapılandırıldı.
- 0–1023 arasındaki ADC değerleri okundu.
- ADC değeri 0–255 aralığına dönüştürülerek OCR1A register'ına aktarıldı.
- LED parlaklığı potansiyometre ile kontrol edildi.
- Acil durdurma kesmesi aktif bırakıldı.

## PWM Hesaplamaları

- Arduino Uno saat frekansı: 16 MHz
- Prescaler: 8
- PWM adım sayısı: 256

**PWM frekansı:**

16.000.000 / (8 × 256) = **7812,5 Hz**

**OCR1A = 64 için görev oranı:**

(64 / 256) × 100 = **%25**

## Elektronik Soruların Cevapları

**1. DC motor neden doğrudan Arduino pinine bağlanamaz?**

Motor, Arduino pininin sağlayabileceğinden daha fazla akıma ihtiyaç duyar. Bu durum mikrodenetleyiciye zarar verebilir.

**2. Arduino ile motor arasına hangi eleman bağlanmalıdır? PWM sinyali nereye uygulanır?**

Transistör veya MOSFET motor sürücü devresi kullanılmalıdır. PWM sinyali uygun bir sürücü üzerinden MOSFET'in gate ucuna veya transistörün base ucuna uygulanır.

**3. Flyback diyotunun görevi nedir?**

Motorun akımı kesildiğinde oluşan ters gerilim darbesini sınırlar ve devre elemanlarını korur.

**4. Optokuplör nedir ve acil durdurma devresinde neden kullanılır?**

Optokuplör, sinyali ışık aracılığıyla aktarır ve iki devre arasında elektriksel yalıtım sağlar. Kontrol devresini yüksek gerilimden ve elektriksel gürültüden korumaya yardımcı olur.

## Karşılaşılan Sorunlar ve Çözümleri

- İlk bağlantıda LED çalışmadı. Bağlantılar kontrol edilerek düzeltildi.
- Acil durdurma mesajı yazdırılmasına rağmen LED sönmüyordu. PWM çıkışı devre dışı bırakılarak pin LOW seviyesine çekildi.
- Potansiyometrenin çalışması, seri monitördeki ADC değerlerinin değişmesiyle kontrol edildi.

## Wokwi Simülasyonu

https://wokwi.com/projects/483211506288130049
