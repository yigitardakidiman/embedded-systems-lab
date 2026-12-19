# ESP32 P2: Buton Kesmesi ve Debounce ile 4 Modlu LED Paneli (`02_gpio_interrupt_debounce`)

Kartın **BOOT** butonu artık polling ile değil **kesmeyle** okunur. Her basış, dört LED'in davranışını bir sonraki moda geçirir:

`KAPALI → TEK → KAYAN → HEPSI_YANIP_SONER → KAPALI ...`

> **Tamamlanma:** 2026-12-19 · ESP-IDF v6.1 · ESP32-D0WD-V3 (rev 3.1), 4 MB flash

## Donanım

| Parça | Adet |
| :--- | :-: |
| ESP-WROOM-32 geliştirme kartı | 1 |
| LED | 4 |
| 220 Ω direnç | 4 |
| Breadboard + jumper kablo | — |

Buton olarak kart üzerindeki **BOOT** (GPIO0) kullanıldı.

## Pin Bağlantıları

| ESP32 Pini | Bağlantı |
| :--- | :--- |
| `GPIO16` | 220 Ω → LED1 anot |
| `GPIO17` | 220 Ω → LED2 anot |
| `GPIO18` | 220 Ω → LED3 anot |
| `GPIO19` | 220 Ω → LED4 anot |
| `GND` | Breadboard GND şeridi → dört LED'in katodu |
| `GPIO0` | Kart üzerindeki BOOT butonu (active-low, dahili pull-up) |

```text
GPIO16 ──[220Ω]──►|──┐
GPIO17 ──[220Ω]──►|──┤
GPIO18 ──[220Ω]──►|──┼── GND
GPIO19 ──[220Ω]──►|──┘
```

Her LED'in kendi direnci var: Paralel LED'ler tek dirençten beslenirse akım eşit bölünmez. Dört LED birden yandığında toplam ≈ 4 × 5.9 mA ≈ 24 mA.

## Modlar

| Mod | Davranış | Zamana bağlı mı? |
| :--- | :--- | :-: |
| `KAPALI` | Dört LED sönük | Hayır |
| `TEK` | Yalnızca GPIO16 yanık | Hayır |
| `KAYAN` | 16 → 17 → 18 → 19 sırayla, 200 ms adımla | Evet |
| `HEPSI_YANIP_SONER` | Dördü birlikte, 200 ms'de bir tersine döner | Evet |

## Mimari

Kod iki ayrı yerde çalışır ve bu iki parça **yalnızca `volatile` bayrak üzerinden** konuşur:

```text
 Donanım: GPIO0'da düşen kenar
        │
        ▼
 ISR (IRAM'de, çok kısa)                 Ana görev (app_main döngüsü, 10 ms'de bir)
 ─────────────────────────               ───────────────────────────────────────────
 simdi = esp_timer_get_time()            bayrak == 1 mi?
 simdi - son_basis >= 30 ms ?   ──bayrak──►   bayrak = 0; mod = sonraki mod
   evet: son_basis = simdi                switch (mod): LED'leri moda göre sür
         bayrak = 1                       vTaskDelay(1)
   hayır: sıçrama, yok say
```

- **Kesme türü `GPIO_INTR_NEGEDGE`:** Yalnızca basma anı (1 → 0). Basılı tutmak yeni kenar üretmediği için mod bir kez değişir.
- **`IRAM_ATTR`:** ISR flash yerine dahili RAM'de durur. Flash erişilemezken gelen kesme çökmeye yol açmaz.
- **Zaman damgalı debounce:** `simdi - son_basis >= 30000` (µs). Taşmaya dayanıklı (B) kalıbı. 30 ms içindeki sıçrama kenarları yok sayılır.
- **Bayrak bir anahtardır, sayaç değil:** `bayrak = 1` (ilk denemedeki `bayrak += 1` iki hızlı basışta 2 olup `== 1` kontrolünü kaçırırdı).
- **İki ayrı `switch`:** Birincisi bayrak kalkınca modu **değiştirir**, ikincisi her turda o anki moda göre LED'leri **sürer**.
- **Bloklamayan desenler:** KAYAN ve HEPSI_YANIP_SONER, uzun `vTaskDelay` yerine yine (B) kalıbını kullanır (`simdi - son_adim >= ADIM_SURESI`). Döngü 10 ms'de bir döndüğü için desen akarken basış anında algılanır.
- **Pin dizisi:** `const gpio_num_t ledler[4]` ile dört LED'e `for` ve indeksle erişilir. `aktif_led = (aktif_led + 1) % 4` başa dönüşü `if` olmadan yapar.
- **Çoklu pin maskesi:** `(1ULL << 16) | (1ULL << 17) | ...` ile dört LED tek `gpio_config_t`'de ayarlandı.

## Kod

Kaynak: [`main/main.c`](main/main.c)

> **Kodun yazımı:** `#define`'lar, `gpio_config_t` ayarları, ISR ve debounce, kesme servisinin kurulması öğrenci tarafından yazıldı. Ana döngünün iskeleti, KAYAN ve HEPSI_YANIP_SONER modlarının kodu öğrencinin isteğiyle agent tarafından verildi; son derleme hatası da öğrencinin isteğiyle agent tarafından düzeltildi.

## Derleme ve Yükleme

```powershell
. C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1
idf.py -p COM4 flash monitor
```

Monitörde her basışta `Mod: 0..3` görülür. Çıkış: `Ctrl + ]`.

## Karşılaşılan Sorunlar → Çözümler

| Belirti | Sebep | Çözüm |
| :--- | :--- | :--- |
| Maske hiçbir pini seçmiyor | Maskeler `&` ile birleştirilmiş; farklı bitlerin AND'i 0 | `\|` (OR) ile birleştirildi |
| ISR'de `simdi`, `son_basis` tanımsız / anlamsız | Değişkenler `#define simdi` ile "tanımlanmış": `#define` metni boşlukla değiştirir, değişken açmaz | Global `int64_t son_basis = 0;` ve `volatile uint8_t bayrak = 0;` |
| Zaman değişkeni tipleri uyuşmuyor | `uint32_t` µs ≈ 71.6 dakikada taşar; `esp_timer_get_time()` `int64_t` döndürür | Tüm zaman değişkenleri `int64_t` |
| Eski `while (1)` içinde yeni döngü, `app_main` kapanmıyor | Kod değiştirilirken eski satırlar silinmemiş | Fazla `while` ve `mod` tanımı silindi; derlenemeyen kodla kartta eski sürüm kalıyordu, LED'ler hiç yanmıyordu |
| `'hepsi_durum' undeclared` + `vTaskDelay` switch'in içinde | Değişken tanımı eksik; `switch`'in kapanış `}`'si dosya sonuna kaymış | Tanım eklendi, `}` yerine kondu |
| `Could not open COM4 ... PermissionError` | Açık kalan `idf.py monitor` | `Ctrl + ]` ile çıkıldı |

## Öğrenilen Kavramlar

- Polling ve kesme farkı: kısa basışı kaçırmak
- ESP-IDF GPIO kesmesi: `intr_type`, `gpio_install_isr_service`, `gpio_isr_handler_add`
- ISR kuralları: kısa tut, `printf`/`vTaskDelay` yok, bayrak kaldır; `IRAM_ATTR`
- `volatile` paylaşılan bayrak
- Zaman damgalı debounce ve taşmaya dayanıklı (B) kalıbı (aynı kalıp üç yerde)
- `enum` + `switch` ile durum makinesi; mod değiştirme ile mod sürme ayrımı
- Dizi + `for`, `%` ile döngüsel indeks
- `#define` ile değişken farkı

## 📖 Teori (embedded-systems-101)
[10 Interrupt](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md) · [04 Kenarlar](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [06 Algoritma](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/06_algoritma_kurma.md)

## Medya
Devrenin çalışma anı fotoğrafı/videosu `media/` klasörüne eklenecek.
