# Gömülü Sistemler Laboratuvarı: Klasör Şeması ve 132 Proje Rehberi (11 Kart × 12 Proje)

Bu doküman, laboratuvar envanterindeki **11 geliştirme kartı**, **16 modül/sensör**, **4 buton**, **40 renkli LED** ve **60 direnç** ile sıfırdan ileri seviyeye uygulanacak **132 projenin** (her kart için 4 Başlangıç + 4 Orta + 4 İleri) klasör şemasını ve teknik yol haritasını içerir.

> **Son revizyon (2026-12):** Envantere `SG90 Servo Motor`, `8x8 Dot Matris`, `4x Buton`, ikinci breadboard ve `Rover 4x4 Arazi Gövde Seti` eklendi; `DHT11` ve `Mikrofon Modülü` envanterden çıktı. Proje listesi baştan yazıldı ve önceki ESP32 projeleri repodan kaldırıldı. Eski sürümler git geçmişinde duruyor.

---

## 📂 1. GitHub Portföy Klasör Şeması

Projeler tamamlandıkça ana dizine (`embedded-systems-lab/`) aşağıdaki isimlendirme standardıyla eklenir. Derleyicilerin (*STM32Cube, TI CCS, Gowin EDA, CMake*) dosya yolu hatası vermemesi için klasör adlarında Türkçe karakter ve boşluk kullanılmaz. `AGENTS.md` kural 6 gereği yalnızca üzerinde çalışılan kartın klasörü açılır.

```text
embedded-systems-lab/
│
├── README.md                          # Ana Portföy Vitrini ve İlerleme Matrisi
├── AGENTS.md                          # Agent çalışma kuralları
├── .gitignore
│
├── 00_docs/                           # Dokümantasyon ve Envanter
│   ├── geliştirme kartı malzeme listesi.xlsx
│   └── proje_semasi_ve_132_proje_rehberi.md
│
├── 01_ESP_WROOM_32/                   # Çift Çekirdek Xtensa LX6, FreeRTOS & Wi-Fi/BLE
│   ├── 01_beginner/                   # P1..P4
│   ├── 02_intermediate/               # P5..P8
│   └── 03_advanced/                   # P9..P12
│
├── 02_RPi_Pico_2_W/                   # RP2350: Çift Cortex-M33 / RISC-V & PIO
├── 03_CRIUS_ATmega2560/               # 8-Bit AVR & Uçuş Kontrol Kartı
├── 04_TI_MSP430G2553/                 # 16-Bit RISC, 512 Byte RAM Bare-Metal
├── 05_TI_MSP430F5529_LP/              # 16-Bit UCS, DMA, 12-Bit ADC & USB
├── 06_TI_TM4C123GXL_TivaC/            # 32-Bit ARM Cortex-M4F (FPU & NVIC)
├── 07_ST_NUCLEO_U575ZI_Q/             # 32-Bit ARM Cortex-M33 (Ultra-Low-Power & TrustZone)
├── 08_ST_P_NUCLEO_WB55/               # 32-Bit Çift Çekirdek (M4 + M0+) & BLE 5.0
├── 09_ST_NUCLEO_H723ZG/               # 32-Bit ARM Cortex-M7 (550 MHz, Cache, DSP, Ethernet)
├── 10_RPi_Zero_W_Linux/               # Embedded Linux (libgpiod, spidev, kernel modülü)
└── 11_Tang_Nano_9K_FPGA/              # Sayısal Donanım Tasarımı (Verilog)
```

### Tekil Proje Klasörü İç Şablonu
Ayrıntılı kurallar `AGENTS.md` bölüm 4'tedir. ESP-IDF için örnek:

```text
01_gpio_blink_and_button/
├── CMakeLists.txt     # Proje derleme reçetesi
├── main/
│   ├── CMakeLists.txt
│   └── main.c         # Kullanıcının yazdığı saf C kodu
├── media/             # Çalışan devrenin fotoğrafı / kısa videosu
├── sdkconfig          # (ESP-IDF) çip yapılandırması
└── README.md          # Proje bittikten sonra en son doldurulur
```

---

## 📊 2. Proje İlerleme Matrisi (11 Kart × 12 Proje)

Laboratuvarda **Dikey (Kart Bazlı) İlerleme Modeli** izlenir. İlk olarak **ESP-WROOM-32** üzerinde ESP-IDF ile `P1..P12` sırayla tamamlanır, ardından sıradaki karta geçilir.

| # | Geliştirme Kartı | P1 | P2 | P3 | P4 | P5 | P6 | P7 | P8 | P9 | P10 | P11 | P12 |
| :-: | :--- | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| **01** | **ESP-WROOM-32** | [✅](../01_ESP_WROOM_32/01_beginner/01_gpio_blink_and_button/) | [✅](../01_ESP_WROOM_32/01_beginner/02_gpio_interrupt_debounce/) | [✅](../01_ESP_WROOM_32/01_beginner/03_gptimer_ledc_breathe/) | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **02** | **Raspberry Pi Pico 2 W** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **03** | **CRIUS ALL IN ONE PRO** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **04** | **TI MSP-EXP430G2** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **05** | **TI MSP430F5529 LP** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **06** | **TI EK-TM4C123GXL** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **07** | **ST NUCLEO-U575ZI-Q** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **08** | **ST P-NUCLEO-WB55** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **09** | **ST NUCLEO-H723ZG** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **10** | **Raspberry Pi Zero W** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |
| **11** | **Tang Nano 9K FPGA** | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ | ⬜ |

---

## ⚠️ 3. Envanter Özeti ve Donanım Güvenliği Notları

| Kategori | Elimizdeki Malzemeler |
| :--- | :--- |
| **Geliştirme Kartları (11)** | `ESP-WROOM-32`, `Raspberry Pi Pico 2 W`, `CRIUS ALL IN ONE PRO`, `TI MSP-EXP430G2`, `TI MSP430F5529 LP`, `TI EK-TM4C123GXL`, `ST NUCLEO-U575ZI-Q`, `ST P-NUCLEO-WB55`, `ST NUCLEO-H723ZG`, `Raspberry Pi Zero W V1.1`, `Tang Nano 9K FPGA` |
| **Ekranlar (3)** | `0.96" 80x160 RGB IPS` (SPI – ST7735), `0.91" 128x32 OLED` (I2C – SSD1306), `8x8 Dot Matris` (SPI – MAX7219 sürücülü modül varsayıldı) |
| **IMU & Mesafe (3)** | `Pololu AltIMU-10 v5` (10-DOF, I2C), `MPU6050` (6-DOF, I2C), `HC-SR04` (Ultrasonik) |
| **Çevresel (3)** | `MLX90614 V1.0` (IR Termometre, SMBus/I2C), `GY-BMP280` (Basınç/Sıcaklık, I2C/SPI), `BMP180` (Basınç/Sıcaklık, I2C) |
| **Ses & Optik (2)** | `MAX4466` (Kazançlı analog mikrofon amfisi), `RPi Camera Multiplexer` |
| **Güç & Aktüatör (5)** | `SG90 Servo Motor`, `Motor Sürücüsü`, `HW-070` (PWM DC motor hız kontrolcüsü), `HW-131` (3.3V/5V breadboard güç), `LiPo Şarj Entegresi` |
| **Mekanik / Robot Platformu** | `Rover 4x4 Arazi Gövde Seti` (pleksi gövde, `4x 6V 250 RPM redüktörlü DC motor`, 60 mm tekerlek, ultrasonik sensör braketi, 6xAA pil yuvası; enkoder ve elektronik yok) |
| **Pasif & Giriş** | `2x Breadboard`, `4x Buton`, `40x LED` (10'ar Kırmızı/Mavi/Sarı/Yeşil), `60x Direnç` (10'ar `220Ω`, `330Ω`, `1kΩ`, `10kΩ`, `100kΩ`, `1MΩ`) |

> [!CAUTION]
> **3.3V / 5V Gerilim Uyumsuzluğu:**
> **CRIUS (ATmega2560)** dışındaki tüm kartlar **3.3V** lojik seviyesinde çalışır.
> - **HC-SR04:** 5V ile beslenir. `Echo` çıkışını 3.3V kartlara doğrudan bağlama; `1kΩ` + `2kΩ` (iki seri `1kΩ`) ile **gerilim bölücü** kur.
> - **SG90 Servo:** Motor akımını (tepe ~650 mA) kartın 3.3V/5V pininden değil, **HW-131** 5V çıkışından besle. Sinyal ucu 3.3V PWM ile sürülebilir. `GND` hatlarını mutlaka ortakla.
> - **8x8 Dot Matris (MAX7219):** 5V ile beslenir. 3.3V `DIN/CLK/CS` sinyalleri çoğu modülde çalışır ama datasheet sınırındadır; titreme veya bozuk görüntü olursa besleme ve sinyal hattını kontrol et.
> - **HW-070:** `Output-` ucunu MOSFET ile GND'ye anahtarlar (low-side). PWM sinyal kaynağı olarak okunacaksa `Output-` ile 3.3V arasına `10kΩ` pull-up bağla.
> - **Rover Motorları:** 4 motoru kartın pinlerinden değil, **Motor Sürücüsü** üzerinden ve pil yuvasından besle. 6xAA = ~9V, motorlar 6V nominal: PWM duty'yi yaklaşık %65 ile sınırla ya da 4xAA kullan. 2 kanallı sürücüde her taraftaki iki motoru paralel bağla (sol/sağ = tank sürüşü). Motor gürültüsü MCU'yu resetlerse lojik ve motor beslemesini ayır, `GND`'yi tek noktada ortakla.
> - **CRIUS (5V):** 3.3V modülleri (OLED, BMP280, IPS) doğrudan bağlama. Kartın kendi I2C hattı seviye dönüştürücülüdür, harici modülleri bu hat üzerinden kullan.

> [!NOTE]
> **Envanterde Olmayanlar (Proje seçimini etkiler):**
> - **Enkoder yok:** Rover motorlarında tekerlek hız/konum geri beslemesi yok. Kapalı çevrim kontrolde geri besleme olarak IMU (jiroskop yaw açısı) kullanıldı.
> - **Potansiyometre yok:** ADC projelerinde analog kaynak olarak `MAX4466`, direnç bölücüler veya çipin dahili sıcaklık sensörü kullanıldı.
> - **Kondansatör yok:** RC filtre gerektiren projeler çıkarıldı.
> - **Kamera yok:** `RPi Camera Multiplexer` kamera modülü eklenene kadar kullanılmıyor.

---

## 🛠️ 4. Kart Bazlı 132 Proje Rehberi

> [!TIP]
> ### 💡 Ortak İlerleme Merdiveni
> Kart değiştiğinde kavramlar değişmez, yalnızca araçlar değişir. Bu yüzden mikrodenetleyici kartlarında ilk 8 proje aynı merdiveni izler; her kartın **ileri seviye** projeleri ise o kartın kendine özgü donanımını işler.
>
> | Seviye | Proje | Kavram | 📖 Teori ([embedded-systems-101](https://github.com/yigitardakidiman/embedded-systems-101)) |
> | :-- | :-- | :-- | :-- |
> | 🟢 Başlangıç | **P1** | GPIO çıkış/giriş: blink, pull-up, active-low buton (polling) | [04](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [07](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/07_gelistirme_ortamlari.md) · [08](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/08_mikrodenetleyici_mimarisi.md) · [03](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md) |
> | 🟢 Başlangıç | **P2** | Harici kesme (ISR), `volatile` bayrak, buton debounce, 4 buton | [10](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [04](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [06](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/06_algoritma_kurma.md) |
> | 🟢 Başlangıç | **P3** | Donanım timer'ı: periyodik kesme, prescaler/periyot hesabı, donanımsal PWM | [11](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [04](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) |
> | 🟢 Başlangıç | **P4** | UART konsol + ADC: `printf` ile veri izleme, basit komut ayrıştırma | [13](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/13_haberlesme_protokolleri.md) · [05](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/05_programlama_temelleri.md) · [12 ADC](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/12_adc_analog_okuma.md) |
> | 🟡 Orta | **P5** | I2C: adres tarama, OLED + sensör okuma, pull-up | [13](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/13_haberlesme_protokolleri.md) · [09](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/09_pointer_ve_struct.md) · [14](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/14_debug_ve_datasheet.md) |
> | 🟡 Orta | **P6** | SPI: 8x8 dot matris veya IPS ekran sürme | [13](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/13_haberlesme_protokolleri.md) · [01](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/01_bit_byte_sayi_sistemleri.md) · [14](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/14_debug_ve_datasheet.md) |
> | 🟡 Orta | **P7** | SG90 servo: 50 Hz PWM, darbe genişliği ↔ açı | [04](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [11](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [03](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md) |
> | 🟡 Orta | **P8** | Input capture / darbe süresi ölçme: HC-SR04 | [04](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [10](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [11](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [03](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md) |
> | 🔴 İleri | **P9–P12** | Karta özgü: RTOS, DMA, düşük güç, kablosuz, çok çekirdek, güvenlik, **Rover 4x4** robot projeleri | Proje bazlı (aşağıda) |
>
> **Çalışma döngüsü:** İlgili 101 notunu tekrar et → projeyi yap → öğrendiğini 101 notunun "🔧 Uygulamada" bölümüne geri yaz. Tam eşleştirme tablosu: [101 README → Uygulama Köprüsü](https://github.com/yigitardakidiman/embedded-systems-101#-uygulama-köprüsü-embedded-systems-lab).
>
> Embedded Linux (`10`) ve FPGA (`11`) kartları aynı kavramları kendi dünyalarının araçlarıyla işler.

---

### 01. ESP-WROOM-32 (`01_ESP_WROOM_32/`)
**Odak:** ESP-IDF sürücü modeli, FreeRTOS görev/kuyruk mimarisi, Wi-Fi/BLE.
**Ekosistem:** ESP-IDF + `idf.py`, `void app_main(void)`.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_gpio_blink_and_button`** — **Harici LED Blink ve Buton Okuma** **[TAMAMLANDI ✅](../01_ESP_WROOM_32/01_beginner/01_gpio_blink_and_button/)** (`LED`, `220Ω`, `Buton`)
   - *Kavram:* `gpio_config_t` ile çıkış/giriş ayarı, dahili pull-up ve active-low buton, polling ile LED kontrolü, `vTaskDelay` ve Task Watchdog.
   - *📖 101:* [04 Sinyaller](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [07 Ortamlar](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/07_gelistirme_ortamlari.md) · [08 MCU](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/08_mikrodenetleyici_mimarisi.md) · [09 Struct](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/09_pointer_ve_struct.md) · [03 Temel Elektronik](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md)
2. **`02_gpio_interrupt_debounce`** — **Buton Kesmesi ve Debounce ile 4 Modlu LED Paneli** **[TAMAMLANDI ✅](../01_ESP_WROOM_32/01_beginner/02_gpio_interrupt_debounce/)** (`4x Buton`, `4x LED`)
   - *Kavram:* `gpio_install_isr_service` + `gpio_isr_handler_add`, `IRAM_ATTR` ISR, ISR'den görev'e `volatile` bayrak veya `xQueueSendFromISR`, zaman tabanlı yazılım debounce.
   - *📖 101:* [10 Interrupt](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [04 Kenarlar](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [06 Algoritma](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/06_algoritma_kurma.md)
3. **`03_gptimer_ledc_breathe`** — **Donanım Timer Kesmesi ve LEDC PWM ile Nefes Alan LED** **[TAMAMLANDI ✅](../01_ESP_WROOM_32/01_beginner/03_gptimer_ledc_breathe/)** (`LED`)
   - *Kavram:* `gptimer` ile çözünürlük/alarm (prescaler/periyot) hesabı, periyodik timer kesmesi, LEDC ile duty çözünürlüğü; `delay` kullanmadan bloklamayan zamanlama.
   - *📖 101:* [11 Timer](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [04 PWM](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [08 AF](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/08_mikrodenetleyici_mimarisi.md)
4. **`04_uart_console_adc_meter`** — **UART Komut Konsolu ve ADC Ses Seviyesi Ölçer** (`MAX4466`, `LED`)
   - *Kavram:* `uart_driver_install` ile UART0 üzerinden satır okuma ve `led on`, `adc?` gibi basit komutları ayrıştırma; `adc_oneshot` + kalibrasyon ile mV okuma.
   - *📖 101:* [13 UART](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/13_haberlesme_protokolleri.md) · [05 Diziler](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/05_programlama_temelleri.md) · [12 ADC](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/12_adc_analog_okuma.md)

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_scan_bmp280_oled`** — **I2C Tarayıcı ve OLED'li Barometre** (`GY-BMP280`, `0.91" OLED`)
   - *Kavram:* `i2c_master` sürücüsü, hattı tarayıp adresleri listeleme, iki cihazı aynı hatta paylaşma, BMP280 kalibrasyon katsayılarıyla sıcaklık/basınç hesabı.
   - *📖 101:* [13 I2C](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/13_haberlesme_protokolleri.md) · [09 Struct](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/09_pointer_ve_struct.md) · [14 Datasheet](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/14_debug_ve_datasheet.md)
6. **`06_spi_max7219_dot_matrix`** — **SPI ile 8x8 Dot Matris Kayan Yazı** (`8x8 Dot Matris`, `4x Buton`)
   - *Kavram:* `spi_master` ile register adres + veri çerçevesi, MAX7219 başlatma dizisi, bit maskeleme ile font tablosundan sütun verisi üretme, butonla hız/yön değiştirme.
   - *📖 101:* [13 SPI](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/13_haberlesme_protokolleri.md) · [01 Bit İşlemleri](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/01_bit_byte_sayi_sistemleri.md) · [14 Register](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/14_debug_ve_datasheet.md)
7. **`07_ledc_servo_angle_control`** — **LEDC ile SG90 Servo Açı Kontrolü** (`SG90`, `HW-131`, `2x Buton`)
   - *Kavram:* 50 Hz PWM ve 0.5–2.5 ms darbe genişliğinin duty değerine çevrilmesi, butonla adım adım açı değiştirme, servonun ayrı güç kaynağından beslenmesi.
   - *📖 101:* [04 Darbe](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [11 PWM](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [03 Güç/Bölücü](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md)
8. **`08_hcsr04_distance_matrix_bar`** — **HC-SR04 Mesafe Ölçümü ve Matris Bar Göstergesi** (`HC-SR04`, `8x8 Dot Matris`, `1kΩ` bölücü)
   - *Kavram:* 10 µs tetik darbesi, Echo süresini GPIO kesmesi + `esp_timer_get_time()` ile mikrosaniye hassasiyetinde ölçme, gerilim bölücü, mesafeyi matriste çubuk olarak gösterme.
   - *📖 101:* [04 Darbe](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [10 Kesme](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [11 Süre/Taşma](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [03 Güç/Bölücü](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md)

#### 🔴 İleri (`03_advanced/`)
9. **`09_freertos_queue_sensor_hub`** — **FreeRTOS Görev Mimarisi ile Sensör Merkezi** (`MPU6050`, `GY-BMP280`, `0.91" OLED`)
   - *Kavram:* Sensör okuma, işleme ve ekran için ayrı görevler, `xQueue` ile veri aktarımı, I2C hattını `mutex` ile koruma, görev öncelikleri ve stack boyutu ölçümü (`uxTaskGetStackHighWaterMark`).
   - *📖 101:* [10 Kritik Bölge](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [09 Struct](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/09_pointer_ve_struct.md) · [15 RTOS](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/15_rtos_temelleri.md)
10. **`10_rover_motor_drive_basics`** — **Rover Sürüş Temelleri: PWM + Yön ile Tank Sürüşü** (`Rover 4x4`, `Motor Sürücüsü`, `4x Buton`)
    - *Kavram:* Sürücünün H-köprü mantığı (IN1/IN2 + EN), LEDC ile sol/sağ hız, hızlanma rampası ile akım darbesini azaltma, 9V pil / 6V motor için duty sınırı, motor ve lojik beslemesini ayırma.
    - *📖 101:* [02 Lojik](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/02_lojik_kapilar.md) · [11 PWM](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [03 Güç/Bölücü](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md) · [16 Motor/H-köprü/Güç](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/16_motor_hkopru_guc.md)
11. **`11_wifi_rover_teleop_dashboard`** — **Wi-Fi ile Uzaktan Kumandalı Rover ve Canlı Telemetri** (`Rover 4x4`, `Motor Sürücüsü`, `MPU6050`, `HC-SR04`)
    - *Kavram:* `esp_wifi` + `esp_http_server` (veya WebSocket) ile tarayıcıdan sürüş, JSON telemetri (mesafe, eğim), bağlantı koparsa motorları durduran güvenlik zaman aşımı (failsafe).
    - *📖 101:* [06 Failsafe Akışı](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/06_algoritma_kurma.md) · [05 C](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/05_programlama_temelleri.md) · [12 ADC1 + Wi-Fi](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/12_adc_analog_okuma.md) · [15 RTOS](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/15_rtos_temelleri.md) · [16 Failsafe Fren](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/16_motor_hkopru_guc.md)
12. **`12_autonomous_obstacle_avoider`** — **Servo Taramalı Otonom Engelden Kaçan Rover** (`Rover 4x4`, `SG90`, `HC-SR04`, `MPU6050`, `0.91" OLED`)
    - *Kavram:* Durum makinesi (ileri → engel → tara → dön), SG90 üzerindeki HC-SR04 ile sol/sağ tarama, jiroskop yaw ile kontrollü dönüş, FreeRTOS görevleri ile sensör/karar/motor ayrımı.
    - *📖 101:* [06 Durum Makinesi](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/06_algoritma_kurma.md) · [10](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [11](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [15 RTOS](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/15_rtos_temelleri.md) · [16 Tank Sürüşü](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/16_motor_hkopru_guc.md)

---

### 02. Raspberry Pi Pico 2 W (`02_RPi_Pico_2_W/`)
**Odak:** PIO durum makineleri, DMA, çift çekirdek, ARM ↔ RISC-V.
**Ekosistem:** Pico C/C++ SDK + CMake + `picotool`, `int main(void)`.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_cyw43_led_and_gpio_button`** — **Dahili LED (CYW43) ve Harici LED/Buton** (`LED`, `Buton`)
   - *Kavram:* Dahili LED'in Wi-Fi çipine bağlı olması (`cyw43_arch`), SIO ile harici GPIO, pull-up buton, UF2 yükleme.
2. **`02_gpio_irq_callback_counter`** — **GPIO Kesme Callback ve Debounce ile Buton Sayacı** (`4x Buton`, `4x LED`)
   - *Kavram:* `gpio_set_irq_enabled_with_callback`, düşen kenar seçimi, `volatile` sayaç, kesme içinde iş yapmama, 4 bitlik sayıyı LED'lerde binary gösterme.
3. **`03_repeating_timer_pwm_slices`** — **Repeating Timer ve PWM Dilimleri ile LED Animasyonu** (`4x LED`)
   - *Kavram:* `add_repeating_timer_ms` ile periyodik kesme, PWM slice/kanal yapısı, `wrap` ve `clkdiv` ile frekans hesabı, `level` ile duty.
4. **`04_uart_cli_adc_temp`** — **UART/USB Konsol ve Dahili Sıcaklık + MAX4466 ADC** (`MAX4466`)
   - *Kavram:* `stdio` USB/UART, `getchar_timeout_us` ile bloklamayan komut okuma, 12-bit ADC, dahili sıcaklık sensörü formülü, ADC kanal çoklama.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_bmp180_oled_station`** — **I2C BMP180 Hava İstasyonu** (`BMP180`, `0.91" OLED`)
   - *Kavram:* `hardware/i2c`, BMP180 oversampling ve dönüşüm bekleme süreleri, SSD1306 için 512 baytlık framebuffer.
6. **`06_spi_ips_status_screen`** — **SPI ST7735 IPS Ekranda Durum Arayüzü** (`0.96" IPS`, `GY-BMP280`)
   - *Kavram:* SPI mod/hız ayarı, `DC/CS/RST` kontrolü, RGB565 renk formatı, pencere adresleme ile metin ve çubuk grafik çizme.
7. **`07_pio_servo_pulse_generator`** — **PIO ile Servo Darbe Üreteci** (`SG90`, `HW-131`, `2x Buton`)
   - *Kavram:* Basit bir PIO programıyla 50 Hz darbe üretme, darbe genişliğini TX FIFO'dan besleme, CPU'yu hiç meşgul etmeden servo sürme.
8. **`08_pio_hcsr04_driver`** — **PIO ile Sıfır CPU Yüklü HC-SR04 Sürücüsü** (`HC-SR04`, `8x8 Dot Matris`)
   - *Kavram:* PIO ile tetik + Echo süresi sayma, sonucu RX FIFO'ya yazma, mesafeyi matriste gösterme.

#### 🔴 İleri (`03_advanced/`)
9. **`09_multicore_fifo_imu_display`** — **Çift Çekirdek: Core1 IMU, Core0 Ekran** (`Pololu AltIMU-10 v5`, `0.96" IPS`)
   - *Kavram:* `multicore_launch_core1`, çekirdekler arası `multicore_fifo`, paylaşılan veride spinlock ve yarış durumu (race condition).
10. **`10_dma_adc_audio_scope`** — **DMA ile ADC Ses Osiloskobu** (`MAX4466`, `0.96" IPS`)
    - *Kavram:* ADC FIFO + DMA ile sabit örnekleme hızında tampon doldurma, iki kanallı ping-pong DMA zinciri, dalga formunu ekrana çizme.
11. **`11_arm_vs_riscv_benchmark`** — **Cortex-M33 ve Hazard3 RISC-V Kıyaslaması** (`MPU6050`, `0.91" OLED`)
    - *Kavram:* Aynı tamamlayıcı filtre kodunu iki mimaride derleyip `time_us_64` ile ölçme; FPU varlığının etkisi.
12. **`12_wifi_udp_rover_gamepad`** — **Wi-Fi UDP ile Gamepad Kontrollü Rover** (`Rover 4x4`, `Motor Sürücüsü`, `MPU6050`)
    - *Kavram:* lwIP ile UDP, bilgisayardaki gamepad'den düşük gecikmeli komut, paket kaybı ve gecikme ölçümü, Core1'de motor döngüsü.

---

### 03. CRIUS ALL IN ONE PRO (`03_CRIUS_ATmega2560/`)
**Odak:** Saf register seviyesi AVR, 5V lojik, kart üzerindeki uçuş sensörleri.
**Ekosistem:** `avr-gcc` + `avrdude` + Makefile, `int main(void)`.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_ddr_port_blink`** — **DDR/PORT/PIN Register'ları ile Blink ve Buton** (`LED`, `Buton`)
   - *Kavram:* `DDRx`, `PORTx` (çıkış ve pull-up), `PINx` (okuma ve toggle), bit maskeleme ile tek pini değiştirme.
2. **`02_int0_external_interrupt`** — **INT0/PCINT Kesmesi ve Debounce** (`4x Buton`, `4x LED`)
   - *Kavram:* `EICRA/EIMSK` ile kenar seçimi, `ISR(INT0_vect)`, `sei()`, `volatile` ve 8-bit MCU'da 16-bit değişken okumanın atomik olmaması (`ATOMIC_BLOCK`).
3. **`03_timer1_ctc_and_fast_pwm`** — **Timer1 CTC Kesmesi ve Fast PWM** (`LED`)
   - *Kavram:* `TCCR1A/B`, prescaler seçimi, `OCR1A` ile CTC periyodu hesabı (`OCR = f/(N·f_hedef) − 1`), Fast PWM ile LED parlaklığı.
4. **`04_usart_ring_buffer_adc`** — **USART Kesmeli Ring Buffer ve ADC Okuma** (`MAX4466`)
   - *Kavram:* `UBRR` baud hesabı, RX kesmesi ile dairesel tampon, `ADMUX/ADCSRA` ile 10-bit ADC, referans gerilimi seçimi.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_twi_onboard_imu_baro`** — **TWI ile Kart Üzerindeki IMU/Barometreyi Okuma** (kart üzerindeki sensörler)
   - *Kavram:* TWI register'ları (`TWBR/TWCR/TWDR/TWSR`) ile START/adres/ACK/STOP adımlarını elle yönetme, durum kodlarını okuma.
6. **`06_spi_max7219_bare_metal`** — **Donanım SPI ile 8x8 Matris** (`8x8 Dot Matris`)
   - *Kavram:* `SPCR/SPSR/SPDR` ile SPI master, CS kontrolü, 5V sistemde seviye uyumu.
7. **`07_timer1_servo_16bit_pwm`** — **Timer1 16-bit PWM ile Hassas Servo** (`SG90`, `HW-131`)
   - *Kavram:* `ICR1` ile 20 ms periyot, `OCR1A` ile 1–2 ms darbe, 16-bit çözünürlüğün açı hassasiyetine etkisi.
8. **`08_input_capture_hcsr04`** — **Input Capture ile HC-SR04** (`HC-SR04`, `0.91" OLED` kart I2C hattında)
   - *Kavram:* `ICP` pini, `ICR` yazmacına donanımsal zaman damgası, kenar yönü değiştirme ve taşma sayımı.

#### 🔴 İleri (`03_advanced/`)
9. **`09_complementary_filter_attitude`** — **Kart Sensörleriyle Tutum (Attitude) Tahmini** (kart üzerindeki IMU)
   - *Kavram:* Sabit nokta (fixed-point) aritmetik, 8-bit MCU'da float maliyeti, tamamlayıcı filtre ile roll/pitch.
10. **`10_eeprom_calibration_store`** — **EEPROM'da Kalibrasyon Saklama** (kart üzerindeki IMU)
    - *Kavram:* Jiroskop ofset kalibrasyonu, `eeprom_update_block`, sağlama toplamı (checksum) ile bozuk veri tespiti.
11. **`11_watchdog_brownout_recovery`** — **Watchdog ve Reset Nedeni Analizi** (`LED`, `Buton`)
    - *Kavram:* `wdt_enable`, `MCUSR` ile reset nedenini okuma, kasıtlı kilitlenme ve güvenli yeniden başlama.
12. **`12_binary_telemetry_protocol`** — **Paketli İkili Telemetri Protokolü** (kart sensörleri, USB-seri)
    - *Kavram:* Başlık + uzunluk + yük + CRC paket formatı, struct paketleme, PC tarafında çözücü ile canlı grafik.

---

### 04. TI MSP-EXP430G2 (`04_TI_MSP430G2553/`)
**Odak:** 512 bayt RAM ile kısıtlı tasarım, ultra düşük güç (LPM), Timer_A.
**Ekosistem:** `msp430-gcc` / CCS, register seviyesi (`msp430.h`).

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_wdt_hold_blink`** — **Watchdog Durdurma ve Kart LED'leri ile Blink** (kart LED'leri, `S2` buton)
   - *Kavram:* `WDTCTL = WDTPW | WDTHOLD`, `PxDIR/PxOUT/PxIN/PxREN` ile pull-up'lı buton.
2. **`02_port_interrupt_lpm4_wake`** — **Port Kesmesi ile LPM4'ten Uyanma** (`4x Buton`, `LED`)
   - *Kavram:* `PxIE/PxIES/PxIFG`, ISR'de bayrak temizleme, `__bis_SR_register(LPM4_bits | GIE)` ve ISR'den uyanma.
3. **`03_timer_a_pwm_aclk`** — **Timer_A ile PWM ve Periyodik Kesme** (`LED`)
   - *Kavram:* `TACTL`, `TACCR0` (periyot) ve `TACCR1` (duty), çıkış modu 7 (reset/set), DCO kalibrasyon sabitleri.
4. **`04_usci_uart_adc10_temp`** — **USCI UART ve ADC10 Dahili Sıcaklık** (`MAX4466`)
   - *Kavram:* USCI_A0 baud ayarı, `ADC10CTL0/1`, dahili sıcaklık sensörü dönüşümü.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_usci_i2c_oled_no_framebuffer`** — **Framebuffer'sız OLED Sürme** (`0.91" OLED`, `BMP180`)
   - *Kavram:* 128x32 OLED framebuffer'ı (512 B) tüm RAM'e eşit; sayfa sayfa doğrudan yazma ve bellek bütçesi hesabı.
6. **`06_usci_spi_dot_matrix`** — **USCI_B SPI ile 8x8 Matris Animasyonu** (`8x8 Dot Matris`)
   - *Kavram:* USCI_B SPI master, animasyon karelerini Flash'ta `const` tutup RAM tasarrufu.
7. **`07_timer_a_servo_sweep`** — **Timer_A ile Servo Tarama** (`SG90`, `HW-131`)
   - *Kavram:* SMCLK 1 MHz ile 20000 sayım = 20 ms, `TACCR1` ile darbe genişliği.
8. **`08_capture_hcsr04_lpm`** — **Capture Modu ile HC-SR04 ve Ölçüm Arası Uyku** (`HC-SR04`, `LED`)
   - *Kavram:* Timer_A capture (`CM_3`, `CCIS`), ölçüm arasında LPM3.

#### 🔴 İleri (`03_advanced/`)
9. **`09_pinosc_capacitive_touch`** — **Pin Osilatörü ile Kapasitif Dokunma** (yalnızca çıplak tel/bakır)
   - *Kavram:* G2553 PinOsc özelliği, Timer_A ile frekans sayma, taban çizgisi ve eşik.
10. **`10_software_uart_timer_a`** — **Timer_A ile Yazılımsal UART** (USB-seri)
    - *Kavram:* Bit zamanlaması, capture/compare ile örnekleme, donanım UART'ın neyi sizin yerinize yaptığı.
11. **`11_power_profile_lpm3`** — **Güç Profili ve Pil Ömrü Tahmini** (`GY-BMP280`)
    - *Kavram:* Aktif/LPM sürelerini ölçme, ortalama akım ve pil ömrü hesabı.
12. **`12_flash_info_segment_logger`** — **Info Flash'a Sensör Kaydı** (`GY-BMP280`)
    - *Kavram:* Flash denetleyici, segment silme, yazma döngüsü ömrü, kalibrasyon verisini (Segment A) koruma.

---

### 05. TI MSP430F5529 LaunchPad (`05_TI_MSP430F5529_LP/`)
**Odak:** UCS saat sistemi, DMA, ADC12, USB, RTC.
**Ekosistem:** CCS / `msp430-gcc` + DriverLib veya register.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_driverlib_blink_button`** — **DriverLib ile Blink ve Buton** (kart LED'leri, `S1/S2`)
   - *Kavram:* DriverLib GPIO API'si ile register erişiminin karşılaştırılması.
2. **`02_port_isr_mode_switch`** — **Port Kesmesi ile Mod Değiştirici** (`4x Buton`, `4x LED`)
   - *Kavram:* Kesme vektörü, `__even_in_range` ile `PxIV`, durum makinesi ile mod geçişleri.
3. **`03_ucs_clock_tree_timer_pwm`** — **UCS Saat Ağacı ve Timer_A PWM** (`LED`)
   - *Kavram:* DCO/FLL ile 25 MHz, MCLK/SMCLK/ACLK ayrımı, saat değişince timer hesabının değişmesi.
4. **`04_uart_adc12_sequence`** — **UART ve ADC12 Çok Kanallı Dizi** (`MAX4466`)
   - *Kavram:* Backchannel UART, ADC12 sequence-of-channels, `ADC12MEMx`.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_mlx90614_smbus`** — **SMBus ile MLX90614 Temassız Termometre** (`MLX90614`, `0.91" OLED`)
   - *Kavram:* Tekrarlı START ile okuma, PEC (CRC-8) doğrulaması.
6. **`06_spi_ips_driver`** — **SPI IPS Ekran Sürücüsü** (`0.96" IPS`)
   - *Kavram:* USCI_B SPI, kendi sürücü katmanını (init/pixel/rect/text) tasarlama.
7. **`07_servo_button_positioner`** — **4 Butonlu Servo Konumlandırıcı** (`SG90`, `4x Buton`)
   - *Kavram:* Hazır konumlar (0°/45°/90°/180°), yumuşak hareket rampası.
8. **`08_timer_capture_pwm_analyzer`** — **HW-070 PWM Sinyal Analizörü** (`HW-070`, `10kΩ`, `0.91" OLED`)
   - *Kavram:* Capture ile yükselen/düşen kenar zamanları, frekans ve duty hesabı.

#### 🔴 İleri (`03_advanced/`)
9. **`09_dma_adc12_audio_buffer`** — **DMA ile ADC12 Örnek Tamponu** (`MAX4466`)
   - *Kavram:* Timer tetikli ADC, DMA ile CPU'suz aktarım, tampon dolunca kesme.
10. **`10_usb_cdc_virtual_com`** — **USB CDC Sanal COM Port** (USB)
    - *Kavram:* USB API stack, enumerasyon, host'a sensör verisi akışı.
11. **`11_rtc_lpm3_wake_logger`** — **RTC_A ile LPM3 Uyku/Uyanma Kaydedici** (`GY-BMP280`)
    - *Kavram:* Takvim modlu RTC, alarm kesmesi ile uyanma.
12. **`12_flash_bank_data_logger`** — **Ana Flash'a Döngüsel Veri Kaydı** (`GY-BMP280`, `MLX90614`)
    - *Kavram:* Sektör yönetimi, aşınma dengeleme (wear leveling) mantığı.

---

### 06. TI EK-TM4C123GXL Tiva C (`06_TI_TM4C123GXL_TivaC/`)
**Odak:** Cortex-M4F, NVIC öncelikleri, FPU, uDMA.
**Ekosistem:** TivaWare / register + `arm-none-eabi-gcc`, `int main(void)`.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_rgb_led_sysctl_gpio`** — **RGB LED ve SW1/SW2** (kart RGB LED'i, butonlar)
   - *Kavram:* `SYSCTL_RCGCGPIO` ile saat açma, `GPIO_DEN/DIR`, `GPIO_DATA` adres maskeleme hilesi, PF0 kilidi (`GPIO_LOCK`).
2. **`02_nvic_gpio_interrupt_priority`** — **NVIC Öncelikleri ve İç İçe Kesmeler** (`4x Buton`, `4x LED`)
   - *Kavram:* `NVIC_PRI`, preemption, iç içe kesme gösterimi, kritik bölge (`__disable_irq`).
3. **`03_systick_and_gptm_pwm`** — **SysTick ve GPTM ile PWM** (`LED`)
   - *Kavram:* SysTick ile 1 ms tick, GPTM PWM modu, PLL ile 80 MHz saat.
4. **`04_uart0_cli_adc`** — **UART0 Komut Satırı ve ADC Sequencer** (`MAX4466`)
   - *Kavram:* Sample sequencer, işlemci tetikli dönüşüm, satır tabanlı komut ayrıştırıcı.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_altimu_reader`** — **AltIMU-10 v5 ile 10-DOF Okuma** (`Pololu AltIMU-10 v5`, `0.91" OLED`)
   - *Kavram:* Birden fazla I2C cihaz, otomatik adres artırma ile çoklu bayt okuma.
6. **`06_ssi_dot_matrix_game`** — **SSI ile Matris Oyunu (Yılan)** (`8x8 Dot Matris`, `4x Buton`)
   - *Kavram:* SSI modülü, oyun döngüsü, sabit tick ile durum güncelleme.
7. **`07_m0pwm_servo`** — **PWM Modülü ile Servo** (`SG90`, `HW-131`)
   - *Kavram:* M0PWM jeneratör, yük (load) ve karşılaştırma değeri hesabı.
8. **`08_wide_timer_capture_hcsr04`** — **Wide Timer Capture ile HC-SR04** (`HC-SR04`, `0.96" IPS`)
   - *Kavram:* Edge-time modu, 32/64-bit wide timer ile taşmasız ölçüm.

#### 🔴 İleri (`03_advanced/`)
9. **`09_fpu_complementary_filter`** — **FPU ile Sensör Füzyonu ve Lazy Stacking** (`MPU6050`)
   - *Kavram:* FPU etkinleştirme, ISR içinde float kullanımı ve bağlam kaydetme maliyeti.
10. **`10_udma_spi_framebuffer`** — **uDMA ile SPI Ekran Tamponu** (`0.96" IPS`)
    - *Kavram:* uDMA kanal kontrol tablosu, ping-pong modu.
11. **`11_cooperative_scheduler`** — **Kendi Kooperatif Zamanlayıcını Yaz** (`4x LED`, `MLX90614`)
    - *Kavram:* Görev tablosu, periyot/son çalışma zamanı, bir RTOS'un neden gerektiğini görme.
12. **`12_rover_gyro_heading_pid`** — **Jiroskop Geri Beslemeli PID ile Düz Giden Rover** (`Rover 4x4`, `Motor Sürücüsü`, `MPU6050`)
    - *Kavram:* Enkoder olmadan yaw açısını geri besleme yapma, FPU ile PID, sabit periyotlu kontrol kesmesi, integral doyması (windup) ve ayar (tuning).

---

### 07. ST NUCLEO-U575ZI-Q (`07_ST_NUCLEO_U575ZI_Q/`)
**Odak:** Cortex-M33, ultra düşük güç, GPDMA/LPBAM, TrustZone.
**Ekosistem:** STM32Cube HAL/LL + CubeMX + CMake, `int main(void)`.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_bsrr_blink_user_button`** — **BSRR ile Atomik Blink ve Kullanıcı Butonu** (`LD1-3`, `B1`)
   - *Kavram:* RCC saat kapısı, `MODER/PUPDR`, `BSRR` ile atomik set/reset, HAL ile register karşılığı.
2. **`02_exti_debounce_modes`** — **EXTI Kesmesi ve Debounce** (`4x Buton`, `4x LED`)
   - *Kavram:* EXTI hattı, NVIC, `HAL_GPIO_EXTI_Falling_Callback`, `volatile` ve `HAL_GetTick` tabanlı debounce.
3. **`03_tim_psc_arr_ccr_pwm`** — **TIM ile PSC/ARR/CCR Hesabı ve PWM** (`LED`)
   - *Kavram:* `f = f_clk / ((PSC+1)(ARR+1))`, 16-bit sınırı, `CCR/(ARR+1)` duty, update kesmesi.
4. **`04_lpuart_printf_adc14`** — **LPUART1 printf ve 14-bit ADC** (`MAX4466`)
   - *Kavram:* `_write` yönlendirme ile `printf`, ADC kalibrasyonu, VREFINT ile gerçek VDDA hesabı.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_bmp280_oled_hal`** — **I2C BMP280 ve OLED** (`GY-BMP280`, `0.91" OLED`)
   - *Kavram:* `HAL_I2C_Mem_Read`, hata dönüş kodlarını ele alma, I2C zamanlama (timing) register'ı.
6. **`06_spi_dma_ips_display`** — **SPI + GPDMA ile IPS Ekran** (`0.96" IPS`)
   - *Kavram:* DMA ile ekran aktarımı, transfer bitince callback.
7. **`07_tim_servo_and_matrix_ui`** — **Servo ve Matris Arayüzü** (`SG90`, `8x8 Dot Matris`, `4x Buton`)
   - *Kavram:* İki timer kanalı, butonla açı seçimi, matriste açı göstergesi.
8. **`08_tim_input_capture_hcsr04`** — **Input Capture ile HC-SR04** (`HC-SR04`, `0.91" OLED`)
   - *Kavram:* İki kanallı capture (PWM input modu), µs çözünürlük ayarı.

#### 🔴 İleri (`03_advanced/`)
9. **`09_stop2_rtc_weather_station`** — **STOP2 + RTC Wakeup Hava İstasyonu** (`GY-BMP280`, `0.91" OLED`)
   - *Kavram:* STOP2 modu, RTC wakeup timer, Forced Mode sensör ölçümü, akım ölçümü (kartın IDD jumper'ı).
10. **`10_lpbam_autonomous_adc`** — **LPBAM ile CPU Uyurken Veri Toplama** (`MAX4466`)
    - *Kavram:* LPTIM + LPDMA + ADC4 otonom zinciri, tampon dolunca uyanma.
11. **`11_trustzone_secure_servo_guard`** — **TrustZone ile Güvenli Servo Sınırlayıcı** (`SG90`, `MLX90614`)
    - *Kavram:* Secure/Non-secure bölme, NSC çağrı kapıları, servo sınırlarını secure tarafta zorlamak.
12. **`12_cordic_fmac_imu`** — **CORDIC ile Hızlandırılmış IMU Açı Hesabı** (`Pololu AltIMU-10 v5`)
    - *Kavram:* Donanım trigonometri hızlandırıcı, yazılım `atan2` ile hız kıyası.

---

### 08. ST P-NUCLEO-WB55 (`08_ST_P_NUCLEO_WB55/`)
**Odak:** Çift çekirdek (M4 uygulama + M0+ radyo), BLE 5.0, IPCC.
**Ekosistem:** STM32CubeWB HAL + STM32_WPAN.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_nucleo_leds_buttons`** — **Kart LED'leri ve 3 Buton** (`LD1-3`, `SW1-3`)
   - *Kavram:* CubeMX ile pin yapılandırma, oluşturulan kodda kullanıcı bölgeleri (`USER CODE`).
2. **`02_exti_shared_lines`** — **EXTI Hat Paylaşımı** (`4x Buton`)
   - *Kavram:* Aynı numaralı pinlerin aynı EXTI hattını paylaşması, `EXTI9_5` gibi ortak vektörler.
3. **`03_lptim_pwm_low_power`** — **LPTIM ile Düşük Güçte PWM** (`LED`)
   - *Kavram:* LSE saat ile LPTIM, Stop modunda çalışan PWM.
4. **`04_usart_adc_vrefint`** — **USART ve ADC** (`MAX4466`)
   - *Kavram:* VREFINT kalibrasyon değeri, oversampling.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_mlx90614_oled`** — **IR Termometre Göstergesi** (`MLX90614`, `0.91" OLED`)
   - *Kavram:* SMBus okuma, emisivite.
6. **`06_spi_matrix_ble_ready_ui`** — **Matris Arayüzü** (`8x8 Dot Matris`)
   - *Kavram:* Ekran katmanını sonraki BLE projesi için soyutlama.
7. **`07_servo_tim_hal`** — **HAL Timer ile Servo** (`SG90`, `HW-131`)
   - *Kavram:* PWM kanalı, `__HAL_TIM_SET_COMPARE`.
8. **`08_hcsr04_capture`** — **HC-SR04 Ölçümü** (`HC-SR04`)
   - *Kavram:* Capture + taşma yönetimi.

#### 🔴 İleri (`03_advanced/`)
9. **`09_ble_gatt_sensor_server`** — **BLE GATT Sensör Sunucusu** (`GY-BMP280`, `MLX90614`)
   - *Kavram:* Özel servis/karakteristik, notify, telefondan okuma.
10. **`10_ble_rover_remote`** — **Telefondan BLE ile Rover Kontrolü** (`Rover 4x4`, `Motor Sürücüsü`, `HC-SR04`)
    - *Kavram:* Yazılabilir karakteristik ile sürüş komutu, mesafeyi notify ile geri gönderme, bağlantı kopunca failsafe.
11. **`11_ipcc_dual_core_debug`** — **IPCC ve Çift Çekirdek Mimarisi** (—)
    - *Kavram:* M4 ↔ M0+ mesajlaşma, FUS/stack güncelleme süreci.
12. **`12_ble_beacon_stop2`** — **BLE Beacon ve Stop2 ile Pil Ömrü** (`GY-BMP280`)
    - *Kavram:* Advertising aralığı ile enerji tüketimi ilişkisi.

---

### 09. ST NUCLEO-H723ZG (`09_ST_NUCLEO_H723ZG/`)
**Odak:** Cortex-M7, cache ve bellek bölgeleri, DSP, Ethernet.
**Ekosistem:** STM32CubeH7 HAL/LL + CMSIS-DSP + LwIP.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_ll_gpio_blink`** — **LL Sürücüleri ile Blink** (`LD1-3`, `B1`)
   - *Kavram:* HAL ile LL farkı, kod boyutu ve hız karşılaştırması.
2. **`02_exti_priority_grouping`** — **Öncelik Gruplaması ve Kesme Gecikmesi** (`4x Buton`, `LED`)
   - *Kavram:* Priority grouping, kesme gecikmesini GPIO toggle ile ölçme.
3. **`03_high_res_timer_pwm`** — **550 MHz'te Timer ve PWM** (`LED`)
   - *Kavram:* Karmaşık saat ağacı (PLL1/2/3, D1/D2/D3 domainleri), APB timer saati çarpanı.
4. **`04_usart3_stlink_adc16`** — **ST-LINK VCP ve 16-bit ADC** (`MAX4466`)
   - *Kavram:* 16-bit ADC, örnekleme süresi ve çözünürlük ilişkisi.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_dual_imu_compare`** — **İki IMU'yu Karşılaştırma** (`MPU6050`, `Pololu AltIMU-10 v5`)
   - *Kavram:* Aynı hatta iki sensör, gürültü ve ofset karşılaştırması.
6. **`06_spi_dma_cache_coherency`** — **DMA ve D-Cache Tutarlılığı** (`0.96" IPS`)
   - *Kavram:* D-cache açıkken DMA'nın eski veriyi göndermesi; `SCB_CleanDCache`, MPU ile non-cacheable bölge.
7. **`07_servo_smooth_trajectory`** — **Servo Yumuşak Yörünge** (`SG90`, `HW-131`)
   - *Kavram:* Trapez hız profili, float ile yörünge hesabı.
8. **`08_hcsr04_matrix_radar`** — **Servo + HC-SR04 Radar** (`SG90`, `HC-SR04`, `0.96" IPS`)
   - *Kavram:* Tarama sırasında mesafe ölçümü, polar → kartezyen çizim.

#### 🔴 İleri (`03_advanced/`)
9. **`09_cmsis_dsp_fft_spectrum`** — **CMSIS-DSP ile FFT Spektrum Analizörü** (`MAX4466`, `0.96" IPS`)
   - *Kavram:* Timer tetikli ADC + DMA, `arm_rfft_fast_f32`, pencereleme, frekans bin'leri.
10. **`10_itcm_dtcm_linker_placement`** — **ITCM/DTCM Yerleşimi ve Linker Script** (—)
    - *Kavram:* Kritik kodu ITCM'e taşıma, `.ld` bölümleri, startup kodunun `.data/.bss` kopyalaması.
11. **`11_lwip_ethernet_web_server`** — **Ethernet Web Sunucusu** (`GY-BMP280`, `SG90`)
    - *Kavram:* LwIP, PHY, DHCP, HTTP üzerinden sensör ve servo.
12. **`12_freertos_trace_profiling`** — **FreeRTOS ve Zamanlama Analizi** (`MAX4466`, `MPU6050`)
    - *Kavram:* Görev zamanlama izleme (trace), CPU yükü, öncelik tersine dönmesi (priority inversion).

---

### 10. Raspberry Pi Zero W (`10_RPi_Zero_W_Linux/`)
**Odak:** Kullanıcı alanından donanım erişimi, Linux sürücü modeli, servisler.
**Ekosistem:** Raspberry Pi OS Lite, C (`libgpiod`, `ioctl`) ve gerektiğinde Python.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_libgpiod_blink_button`** — **libgpiod ile Blink ve Buton** (`LED`, `Buton`)
   - *Kavram:* `/dev/gpiochipN`, line request, sysfs GPIO'nun neden terk edildiği.
2. **`02_gpio_edge_events_poll`** — **Kenar Olaylarını poll() ile Bekleme** (`4x Buton`)
   - *Kavram:* Kernel tarafında kesme, kullanıcı alanında olay okuma, debounce ayarı.
3. **`03_hardware_pwm_sysfs`** — **Donanım PWM ile LED ve Servo** (`LED`, `SG90`, `HW-131`)
   - *Kavram:* `dtoverlay=pwm`, `/sys/class/pwm`, periyot ve duty nanosaniye.
4. **`04_uart_link_to_mcu`** — **UART ile Mikrodenetleyiciye Bağlanma** (ESP32 veya Pico)
   - *Kavram:* `/dev/serial0`, `termios`, Linux ↔ MCU iletişimi.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_i2c_dev_bmp280_reader`** — **/dev/i2c ile BMP280** (`GY-BMP280`)
   - *Kavram:* `i2cdetect`, `ioctl(I2C_SLAVE)`, kullanıcı alanında sürücü yazma.
6. **`06_spidev_dot_matrix`** — **spidev ile 8x8 Matris** (`8x8 Dot Matris`)
   - *Kavram:* `SPI_IOC_MESSAGE`, mod/hız ayarı.
7. **`07_systemd_sensor_daemon`** — **systemd Sensör Servisi** (`GY-BMP280`, `MLX90614`)
   - *Kavram:* Unit dosyası, açılışta başlama, journald ile log.
8. **`08_hcsr04_timing_jitter`** — **Linux'ta Zamanlama Belirsizliği Deneyi** (`HC-SR04`)
   - *Kavram:* Kullanıcı alanında µs ölçümünün titremesi (jitter); neden gerçek zamanlı işler MCU'ya verilir.

#### 🔴 İleri (`03_advanced/`)
9. **`09_device_tree_iio_bmp280`** — **Device Tree ve Hazır IIO Sürücüsü** (`GY-BMP280`)
   - *Kavram:* Overlay ile cihazı kernel'e tanıtma, `/sys/bus/iio` üzerinden okuma.
10. **`10_char_device_kernel_module`** — **Kendi Karakter Sürücün** (`LED`, `Buton`)
    - *Kavram:* Kernel modülü, `file_operations`, kernel içinde GPIO kesmesi.
11. **`11_buildroot_minimal_image`** — **Buildroot ile Minimal İmaj** (—)
    - *Kavram:* Çapraz derleme zinciri, rootfs, açılış süresi.
12. **`12_mqtt_gateway_for_mcus`** — **MCU'lar için MQTT Ağ Geçidi** (ESP32 + sensörler)
    - *Kavram:* Mosquitto broker, ESP32'den veri toplama, basit web panel.

---

### 11. Tang Nano 9K FPGA (`11_Tang_Nano_9K_FPGA/`)
**Odak:** Sayısal tasarım: saat, sayıcı, durum makinesi, protokolü donanımda üretme.
**Ekosistem:** Gowin EDA veya açık araçlar (Yosys + nextpnr + openFPGALoader), Verilog.

#### 🟢 Başlangıç (`01_beginner/`)
1. **`01_clock_divider_blink`** — **27 MHz'den Saat Bölücü ile Blink** (kart LED'leri)
   - *Kavram:* Sayıcı, bit genişliği hesabı, kombinasyonel ve ardışıl mantık farkı.
2. **`02_button_sync_debounce_edge`** — **Senkronizasyon, Debounce ve Kenar Algılama** (`4x Buton`, kart LED'leri)
   - *Kavram:* İki flip-flop senkronizör (metastabilite), debounce sayıcısı, yükselen kenar darbesi.
3. **`03_pwm_generator_module`** — **Parametrik PWM Modülü** (`LED`)
   - *Kavram:* Modül parametreleri, sayıcı + karşılaştırıcı, testbench ile simülasyon.
4. **`04_uart_tx_hello`** — **UART TX ile PC'ye Mesaj** (USB-seri)
   - *Kavram:* Baud tick üretimi, kaydırma yazmacı, durum makinesi.

#### 🟡 Orta (`02_intermediate/`)
5. **`05_uart_rx_command_fsm`** — **UART RX ve Komut Durum Makinesi** (kart LED'leri)
   - *Kavram:* Bitin ortasında örnekleme, komut ayrıştırma FSM'i.
6. **`06_spi_master_max7219`** — **Donanımda SPI Master ile Matris** (`8x8 Dot Matris`)
   - *Kavram:* SPI zamanlaması, başlatma ROM'u, BRAM'de görüntü.
7. **`07_servo_pwm_peripheral`** — **Servo PWM Çevre Birimi** (`SG90`, `HW-131`, `2x Buton`)
   - *Kavram:* Mikrosaniye çözünürlüklü darbe, butonla açı.
8. **`08_hcsr04_pulse_meter`** — **Donanımda Darbe Genişliği Ölçer** (`HC-SR04`, `8x8 Dot Matris`)
   - *Kavram:* Sayıcı ile süre ölçümü, cm'e çevirme için sabit nokta çarpma.

#### 🔴 İleri (`03_advanced/`)
9. **`09_i2c_master_oled`** — **Donanımda I2C Master ile OLED** (`0.91" OLED`)
   - *Kavram:* Open-drain çift yönlü pin (`inout`), START/STOP/ACK durum makinesi.
10. **`10_matrix_game_fsm`** — **Matriste Oyun** (`8x8 Dot Matris`, `4x Buton`)
    - *Kavram:* Oyun mantığını tamamen donanımda kurma, LFSR ile rastgele sayı.
11. **`11_bram_logic_analyzer`** — **BRAM'li Lojik Analizör** (`HW-070`, USB-seri)
    - *Kavram:* Tetikleme, örnekleri BRAM'e yazma, UART ile PC'ye dökme.
12. **`12_picorv32_soft_cpu_soc`** — **Soft RISC-V CPU ve Kendi Çevre Birimlerin** (önceki modüller)
    - *Kavram:* PicoRV32 çekirdeği, memory-mapped I/O ile kendi UART/PWM/SPI modüllerini C'den sürme.
