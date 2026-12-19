# ESP32 P1: Harici LED ve Buton ile Toggle (`01_gpio_blink_and_button`)

Kartın üzerindeki **BOOT** butonuna her basışta harici LED'in durumu değişir (toggle). Basılı tutmak LED'i değiştirmez; yalnızca basış anı (düşen kenar) algılanır.

> **Tamamlanma:** 2026-12-19 · ESP-IDF v6.1 · ESP32-D0WD-V3 (rev 3.1), 4 MB flash

## Donanım

| Parça | Adet |
| :--- | :-: |
| ESP-WROOM-32 geliştirme kartı (USB-seri: CH9102) | 1 |
| Kırmızı LED | 1 |
| 220 Ω direnç | 1 |
| Breadboard + jumper kablo | — |

Buton olarak kartın üzerindeki **BOOT** butonu kullanıldı (harici buton gerekmez).

## Pin Bağlantıları

| ESP32 Pini | Bağlantı | Not |
| :--- | :--- | :--- |
| `GPIO18` | 220 Ω → LED anot (uzun bacak) | Çıkış |
| `GND` | LED katot (kısa bacak) | |
| `GPIO0` | Kart üzerindeki BOOT butonu → GND | Giriş, active-low, dahili pull-up açık |

```text
 GPIO18 ──[ 220 Ω ]──►|── GND        LED akımı ≈ (3.3 − 2.0) / 220 ≈ 5.9 mA
                     LED
 GPIO0  ──[ BOOT ]────── GND          Basılı: 0, bırakılmış: 1
```

### Pin seçimi gerekçesi
- **GPIO18:** Genel amaçlı pin. Kartın kendi LED'i GPIO2'de (strapping pini), bu yüzden harici LED için ayrı bir pin seçildi.
- **GPIO0 (BOOT):** Strapping pini. Kart **açılırken** basılı tutulursa çip yükleme moduna girer; açıldıktan sonra normal giriş olarak kullanılabilir.
- Kaçınılan pinler: GPIO1/3 (seri konsol UART), GPIO6–11 (dahili flash), GPIO34–39 (yalnızca giriş, dahili pull-up yok).

## Çalışma Mantığı

1. İki `gpio_config_t` ile pinler ayarlanır: LED çıkış, buton giriş + dahili pull-up. Maske `1ULL << PIN` (64 bit; `1 << 34` gibi büyük pinlerde 32 bitlik `int` taşar).
2. Döngüde buton okunur ve bir önceki okumayla karşılaştırılır. `onceki == 1 && simdiki == 0` → **düşen kenar = basış anı**.
3. Basış anında `led_durum = !led_durum;` ile durum tersine çevrilir ve LED'e yazılır.
4. Her turun sonunda `onceki = simdiki;` ve `vTaskDelay(10)` (10 tick = **100 ms**; görev işlemciyi bırakır, Task Watchdog tetiklenmez).

> **Fark edilmeyen debounce:** Buton 100 ms'de bir okunduğu için 1–10 ms süren kontak sıçraması (bounce) iki okuma arasında bitiyor. Bekleme, farkında olmadan periyodik örneklemeli bir debounce görevi görüyor ([101 Konu 10.5](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/10_interrupt_kesme.md)). Kesmeyle okunan P2'de bu sorun gerçek olarak karşıya çıkacak.

## Kod

Kaynak: [`main/main.c`](main/main.c)

## Derleme ve Yükleme

```powershell
. C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1
idf.py -p COM4 flash monitor
```

Monitörden çıkış: `Ctrl + ]`. Yeniden yüklemeden önce monitörü mutlaka kapat (aşağıdaki "port meşgul" sorunu).

## Karşılaşılan Sorunlar → Çözümler

| Belirti | Sebep | Çözüm |
| :--- | :--- | :--- |
| LED hiç yanmıyor (kod çalışıyor, `Calling app_main()` görünüyor) | Breadboard'da LED bacağı direncin satırı yerine **yandaki satıra** takılmış | Hata ayıklama için LED kablosu GPIO18'den 3V3'e alındı → yine yanmadı → sorun devrede bulundu, satır düzeltildi |
| `error: expected identifier or '(' before 'while'` | `app_main`'in kapanış `}`'si `while`'dan önce kalmış; döngü fonksiyonun dışında | `}` döngünün sonrasına taşındı |
| `error: self-comparison always evaluates to false`, `statement with no effect` | `led_durum != led_durum;` → `!=` yalnızca karşılaştırır, değer atamaz | `led_durum = !led_durum;` (ESP-IDF uyarıları hataya çevirdiği için `-Werror` bu sessiz mantık hatasını derlemede yakaladı) |
| `if (buton = 1)` her zaman doğru | `=` atama, `==` karşılaştırma | `if (buton == 1)` |
| `Could not open COM4 ... FileNotFoundError` | USB kablosu gevşemiş | Kablo yeniden takıldı |
| `Could not open COM4 ... PermissionError (Erişim engellendi)` | Önceki `idf.py monitor` oturumları COM4'ü tutuyordu | Eski monitörlerden `Ctrl + ]` ile çıkıldı |

## Öğrenilen Kavramlar

- LED akım sınırlama direnci hesabı ve devreyi adım adım eleyerek hata bulma
- ESP32 pin kısıtları: flash pinleri, yalnızca giriş pinleri, strapping pinleri
- `gpio_config_t` struct'ı, adresle aktarım (`&`), 64 bit bit maskesi (`1ULL`)
- Active-low buton, dahili pull-up, polling
- Kenar algılama (önceki/şimdiki okuma) ve toggle (`x = !x`)
- FreeRTOS tick: `vTaskDelay(n)` **tick** alır; ms için `n / portTICK_PERIOD_MS`
- Derleyici hata mesajı okumak (`dosya:satır:sütun`)

## 📖 Teori (embedded-systems-101)
[03 Temel Elektronik](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/03_temel_elektronik.md) · [04 Sinyaller](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/04_elektriksel_sinyaller.md) · [07 Ortamlar](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/07_gelistirme_ortamlari.md) · [08 MCU](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/08_mikrodenetleyici_mimarisi.md) · [09 Struct](https://github.com/yigitardakidiman/embedded-systems-101/blob/main/notes/09_pointer_ve_struct.md)

## Medya
Devrenin çalışma anı fotoğrafı/videosu `media/` klasörüne eklenecek.
