# Yapay Zeka Devrinde Gömülü Kodu Kendin Yazmak Neden Hâlâ Önemli?

> Bu repodaki **"öğrenci yazar, agent rehberlik eder"** kuralının ([AGENTS.md](../AGENTS.md) §1) gerekçesi.

**Kısa cevap:** Kodu sıfırdan *yazmanın* önemi azalıyor. Kodu *okuyup doğru mu yanlış mı olduğuna karar verebilmenin* önemi artıyor. Bu ikincisi de pratikte ancak birincisini bir süre yapmış birinin elinde oluyor.

## Neyin önemi azalıyor
- **Sözdizimi ve ezber:** `gpio_config_t` alanlarının sırası, `ledc_timer_config` parametreleri, `switch` yazımı. Bunları yapay zeka saniyeler içinde yazar. Eksik `;` veya değişken adında Türkçe karakter gibi hataları da derleyici zaten yakalar.
- **Boilerplate:** Proje iskeleti, sürücü başlatma kodu, CMake dosyaları.

## Neyin önemi artıyor
Gömülüde yapay zekanın ürettiği kodu **gerçekte donanım test eder** ve donanım hataları çoğu zaman sessizdir:

| Kavram ([101](https://github.com/yigitardakidiman/embedded-systems-101)) | Yanlış yazılırsa ne olur? |
|---|---|
| `volatile` eksik (Konu 10) | `-O0`'da çalışır, `-O2`'de kilitlenir. Derleyici uyarı vermez. |
| Kritik bölge eksik (Konu 10.4) | Haftada bir olay kaybolur. Testte görülmez. |
| PSC = 72000 (Konu 11) | 16 bite sığmaz, sessizce kesilir, timer yanlış hızda çalışır. |
| `simdi >= son + T` (Konu 11) | Sayaç taştığında (`uint32_t` ms için ≈ 49 gün) erken tetiklenir. |
| `case GERI: rover_ileri();` (Konu 6) | Derlenir, rover ters yöne gider. |
| 1k + 1k bölücü, 5V Echo (Konu 3) | "Çalışıyor" görünür, gürültüde aralıklı hata verir. |

Bunların hiçbiri derleme hatası değil. Yapay zeka da insanlar gibi bu hataları yapar. Gömülüde ek bir sorun var: **Senin devreni görmez.** Hangi pine ne bağlı, kablo ne kadar uzun, pil kaç volta düştü bilmez. Datasheet errata maddelerini kaçırabilir, var olmayan register adlarını kendinden emin bir şekilde uydurabilir.

Bu yüzden gömülü mühendisin işi kayıyor: Kodu yazmaktan çok **yazılan kodu donanıma karşı sorgulamak**, osiloskop ve multimetreyle ölçmek, datasheet'le karşılaştırmak. Güvenlik kritik alanlarda (otomotiv, medikal) sorumluluk da hâlâ insanda.

## Neden yine de kendin yazıyorsun?
**Okuyarak hata bulma becerisi, yazarak kazanılır.** Kritik bölgeyi bir kez kendin kurmadıysan, yapay zekanın kodunda eksik olduğunu fark edemezsin. Bir kez yanlış PSC hesaplamadıysan 72000'in neden imkansız olduğu gözüne çarpmaz. Scaffold kuralının amacı ezber değil, bu muhakemeyi kurmaktır.

## Uygulama
- **Temel aşama** (101 ve her kartın P1–P8 projeleri): Kodu kendin yaz. Hedef mekanizmayı içselleştirmek.
- **Sonraki aşama:** Yapay zekayı araç olarak kullan. Ürettiği her kodu "bu donanımda gerçekte ne olur?" diye sorgula ve ölçerek doğrula.
- **Ezberleme:** API çağrıları, struct alanları, fonksiyon adları.
- **Mutlaka anla:** Timer hesabı, kesme ve yarış durumu, bellek (Flash/RAM), elektriksel sınırlar, haberleşme zamanlaması. Yapay zekanın en sık sessizce yanıldığı yerler bunlar.

> İş görüşmeleri de bu yöne kayıyor: "Şu fonksiyonu yaz" yerine giderek daha çok "Bu kodda ne yanlış?", "Bu kart sahada neden resetleniyor?" soruluyor.
