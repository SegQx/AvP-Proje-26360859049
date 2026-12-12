# Malzeme Laboratuvarı Isıl Deney Simülasyonu (C)

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği **Algoritmalar ve Programlama** dersi proje ödevi için C programlama diliyle geliştirilmiş, konsol tabanlı ısıl deney simülasyonudur.

## Proje Özeti

Program, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme (**Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam**) üzerinde dokuz farklı ısıl deneyi gerçekleştirme simülasyonudur. Açılışta mühendis adı ve laboratuvar sicil numarası alınır; yapılan tüm deneyler bu bilgilerle birlikte düzenli bir **Deney Tutanağı** formatında çıktı verir ve her deney sonunda en yüksek ile en düşük sonucu veren malzeme ayrıca belirtilir.

## Simülasyondaki Deneyler

1. **Isı Miktarı Deneyi** ($Q = m \cdot c \cdot \Delta T$)
2. **Sıcaklık Değişimi Deneyi** ($\Delta T = \frac{Q}{m \cdot c}$)
3. **Kütle Ölçüm Deneyi** ($m = \rho \cdot V$)
4. **Isı Sığası Deneyi** ($C = \rho \cdot V \cdot c$)
5. **Boyca Uzama Deneyi** ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$, $L = L_0 + \Delta L$)
6. **Hacimce Genleşme Deneyi** ($\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$)
7. **Isı İletimi Deneyi** ($P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$)
8. **Isıtıcı Süresi Deneyi** ($t = \frac{m \cdot c \cdot \Delta T}{P}$, saniye ve `dk : sn` biçimi)
9. **Isıl Denge (Kalorimetre) Deneyi** ($T_{\text{son}} = \frac{m_1 \cdot c \cdot T_1 + m_2 \cdot c_{\text{su}} \cdot T_2}{m_1 \cdot c + m_2 \cdot c_{\text{su}}}$)

## Teknik Özellikler ve Kısıtlara Uyum

- **Yalnızca Standart C Kütüphaneleri:** `<stdio.h>`, `<stdlib.h>`, `<string.h>`
- **Paralel Dizi Mimarisi:** `struct` kullanılmadan, sekiz malzemenin adı ve fiziksel sabitleri aynı indisli paralel dizilerde tutulur; suyun özgül ısısı `const double C_SU = 4186;` olarak tanımlanır.
- **İşaretçi (Pointer) Aritmetiği:** Dizi tanımları dışında tüm eleman erişimleri `*(ptr + i)` biçiminde işaretçi aritmetiği ile yapılır.
- **Dinamik Bellek Yönetimi:** Her deney fonksiyonunda 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free` ile serbest bırakılır.
- **Ortak Karşılaştırma Fonksiyonu:** `enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)` işaretli değerlerle karşılaştırma yapar ve eşitlikte indisi küçük malzemeyi korur.
- **Girdi Doğrulama:**
  - Kütle, uzunluk, alan, hacim, kalınlık ve güç için negatif değerler yalnızca ternary (`? :`) operatörüyle pozitife çevrilir (`if`, `abs`, `fabs` kullanılmaz).
  - Sıfıra bölme riski taşıyan girişler (`m = 0`, `d = 0`, `P = 0`, `m1 = m2 = 0`), Deney 8'de negatif $\Delta T$, menü dışı seçimler ve geçersiz sayısal metinler (`abc`, `2a`, `12` vb.) kullanıcı uyarıyla yönlendirilerek yeniden istenir.


## Dosya Yapısı

```text
.
├── 26360859049_EgeSuvari.c        # Kaynak kod
├── 26360859049_EgeSuvari.pdf      # Proje raporu
├── ekran_goruntuleri/         # Raporda kullanılan konsol ve kod ekran görüntüleri
└── README.md                  # Depo tanıtım dosyası
```

## Öğrenci Bilgileri

- **Ad Soyad:** Ege Suvari
- **Öğrenci No:** 26360859049
- **Şube:** 2
- **Ders:** Algoritmalar ve Programlama (2026–2027 Güz Dönemi)
