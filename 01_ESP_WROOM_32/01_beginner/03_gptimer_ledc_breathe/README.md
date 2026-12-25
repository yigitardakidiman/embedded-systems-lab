# ESP32 P3: Donanım Timer Kesmesi ve LEDC PWM ile Nefes Alan LED (`03_gptimer_ledc_breathe`)

Tek bir LED nefes alır gibi yumuşakça parlayıp söner. Parlaklığı **LEDC** donanımı (PWM), adımların zamanını ise **GPTimer** kesmesi belirler. Döngüde uzun bir bekleme yoktur.

> **Tamamlanma:** 2026-12-25 · ESP-IDF v6.1 · ESP32-D0WD-V3 (rev 3.1), 4 MB flash

## Donanım

| Parça | Adet |
| :--- | :-: |
| ESP-WROOM-32 geliştirme kartı | 1 |
| LED | 1 |
| 220 Ω direnç | 1 |
| Breadboard + jumper kablo | — |

## Pin Bağlantıları

| ESP32 Pini | Bağlantı |
| :--- | :--- |
| `GPIO18` | LED anot (uzun bacak) |
| `GND` | 220 Ω → LED katot (kısa bacak) |

```text
GPIO18 ──►|──[ 220 Ω ]── GND
         LED
```

Direnç burada LED'den **sonra**. P1'de önceydi; seri devrede akım her noktada aynı olduğu için ikisi de geçerlidir.

## Mimari

| Parça | Görevi | Kim çalıştırıyor? |
| :--- | :--- | :--- |
| LEDC | 5 kHz PWM, duty = parlaklık | Donanım |
| GPTimer + ISR | 10 ms'de bir `bayrak = 1` | Donanım + çok kısa kod |
| `while (1)` | Bayrağı görünce duty'yi bir adım değiştir | Ana görev |

### Timer hesabı
80 MHz / 80 = 1 MHz → 1 sayım = 1 µs. 10 ms için **10000** sayım.

| STM32 yazmacı | ESP-IDF karşılığı |
| :--- | :--- |
| `PSC = 79` | `resolution_hz = 1000000` |
| `ARR = 9999` | `alarm_count = 10000` (−1 yok) |

`auto_reload_on_alarm` sayacı her alarmda 0'a döndürür, böylece kesme periyodik gelir.

### PWM hesabı
10 bit → 2¹⁰ = 1024 adım. duty oranı = değer / 1024: `512` → %50, `50` → ≈ %5.

### Nefes
- `duty` nerede olduğumuzu, `yon` (+1 / −1) nereye gittiğimizi tutar: `duty = duty + yon * DUTY_ADIM`.
- Uçlarda `>=` ve `<=` kullanılır. Adım tepe değerini tam tutturmazsa (ör. adım 7: 994 → 1001) `==` hiç yakalayamazdı.
- Hız tek sabitle değişir:

| `DUTY_ADIM` | 0 → 1000 süresi | Tam nefes |
| :-: | :-: | :-: |
| 5 | 200 adım = 2 s | 4 s |
| **20** (kullanılan) | 50 adım = 0,5 s | 1 s |

- `ledc_set_duty` yeni değeri hazırlar, `ledc_update_duty` devreye alır. İkisi birlikte gerekir.

## Kod

Kaynak: [`main/main.c`](main/main.c)

> **Kodun yazımı:** Sabitler, LEDC değerleri, ISR'nin gövdesi ve nefes mantığı (sözde kod ve uç koşulları) öğrenciye ait. LEDC, GPTimer ve döngü blokları agent tarafından boşluklu iskelet olarak verildi. Timer bloğundaki iki yazım hatası (`;` ve `timer_isr()`) ile son temizlik öğrencinin isteğiyle agent tarafından yapıldı.

## Derleme ve Yükleme

```powershell
. C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1
idf.py -p COM4 flash monitor
```

## Karşılaşılan Sorunlar → Çözümler

| Belirti | Sebep | Çözüm |
| :--- | :--- | :--- |
| LEDC kodu `app_main`'in dışında kalmış | Fonksiyon dışında yalnızca tanım yapılabilir, komut çalıştırılamaz | Blok `app_main`'in içine taşındı |
| `resolution_hz = 256` | Duty sorusundaki sayı timer'ın sayma hızıyla karışmış; 10000 sayım ≈ 39 s sürerdi | `1000000` |
| `alarm_count = DUTY_ADIM` | Parlaklık sabiti zaman yerine kullanılmış; 5 µs'de bir kesme isterdi | `ALARM_SAYISI` |
| `too few arguments to function 'timer_isr'` | `timer_isr()` fonksiyonu çağırır | Parantezsiz `timer_isr` (fonksiyonun adresi) |

## Öğrenilen Kavramlar

- Donanım timer'ı ile periyodik kesme; çözünürlük ve alarm hesabı
- LEDC: timer (frekans, çözünürlük) ve kanal (pin, duty) ayrımı
- Duty çözünürlüğü ve parlaklık seviyesi sayısı
- Yön değişkeniyle ileri-geri giden değer
- Geri çağırma (callback): fonksiyonu çağırmak yerine adresini vermek

## 📖 Teori (embedded-systems-101)
[11 Timer](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/11_timer_ve_zamanlama.md) · [04 PWM](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [08 AF](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/08_mikrodenetleyici_mimarisi.md)

## Medya
Devrenin çalışma anı fotoğrafı/videosu `media/` klasörüne eklenecek.
