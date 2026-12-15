# AVP-DONEM-PROJESI-2026-2027
# Isıl Deney Simülasyonu Projesi
---
Hazırlayan: [Enes Seçmen] Öğrenci No: [25360859307] Ders: Algoritmalar ve Programlama / Şube 1 (2026-2027 Güz)
---

Bursa Teknik Üniversitesi **Algoritmalar ve Programlama** dersi dönem projesi için hazırladığım C uygulaması.

##  Proje Hakkında
Bu proje, konsol üzerinden çalışan bir ısıl deney simülasyonudur. Bir malzeme mühendisi olarak adınızı ve sicil numaranızı girip, laboratuvardaki 8 farklı malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) için ısıl deneyler yapabiliyorsunuz. Sonuçlar deney tutanağı şeklinde yazdırılıyor ve en yüksek / en düşük malzeme gösteriliyor.

Proje tamamen **C dili** ile yazılmıştır ve ödevde belirtilen **Pointer** ve **dinamik bellek** kurallarına uygun olarak hazırlanmıştır.
* **Bu proje bireysel olarak hazırlanmıştır.**

##  İçerikteki Deneyler
Programda şu 9 ısıl deney yapılabiliyor:
1. Isı Miktarı
2. Sıcaklık Değişimi
3. Kütle Ölçümü
4. Isı Sığası
5. Boyca Uzama
6. Hacimce Genleşme
7. Isı İletimi
8. Isıtıcı Süresi
9. Isıl Denge (Kalorimetre)

## Teknik Özellikler
* **Paralel diziler:** Malzeme bilgileri struct yerine aynı indisli dizilerde tutuldu.
* **Pointer kullanımı:** Dizilere erişim `dizi[i]` yerine pointer aritmetiği ile yapıldı.
* **Dinamik bellek:** Her deneyde sonuç dizisi `malloc` ile ayrılıp `free` ile bırakılıyor.
* **Hata yönetimi:** Negatif değer girilirse Ternary Operator (`? :`) ile düzeltiliyor. Sıfıra bölme ve menü dışı seçimde tekrar değer isteniyor.
* **Modüler yapı:** Her deney ayrı bir fonksiyon olarak yazıldı.

##  Nasıl Çalıştırılır?
Bilgisayarınızda herhangi bir C compiler varsa:
1. `25360859307_EnesSecmen.c` dosyasını açın.
2. Derleyip çalıştırın.
3. Konsol ekranından adınızı ve sicil numaranızı girip deneyleri seçebilirsiniz. Çıkmak için `0` girin.

---
**Hazırlayan:** [Enes Seçmen]
**Öğrenci No:** [25360859307]
**Ders:** Algoritmalar ve Programlama / Şube 1 (2026-2027 Güz)
