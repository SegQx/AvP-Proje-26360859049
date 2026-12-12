// BLM0111 - Malzeme laboratuvarı ısıl deney simülasyonu
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const double C_SU = 4186;

// Ad soyad ve sicil için satırı, sayılar için tek kelimeyi okuruz.
// Son karakteri metnin bittiğini gösteren '\0' için ayırırız.
void metin_oku(char *metin, int kapasite, int tam_satir){
    for(;;){
        int uzunluk=0;
        int fazla=0;
        char harf='\0';

        // İlk karakterden önceki boşlukları ve satır sonlarını geç.
        scanf(" %c",&harf);
        if(harf=='\0') exit(0);

        while(harf!='\0' && harf!='\n' && harf!='\r'){
            if(!tam_satir && (harf==' ' || harf=='\t')) break;

            if(uzunluk<kapasite-1){
                *(metin+uzunluk)=harf;
                uzunluk++;
            }else{
                fazla=1;
            }
            harf='\0';
            scanf("%c",&harf);
        }
        *(metin+uzunluk)='\0';
        if(!fazla) return;
        printf("Girdi fazla uzun, tekrar giriniz: ");
    }
}

// Menü tek rakamdan oluşur. Mesela 12 veya 2a deney numarası olamaz.
int secim_oku(void){
    char cevap[50];
    for(;;){
        printf("Seciminiz (0-9): ");
        metin_oku(cevap,sizeof(cevap),0);
        if(strlen(cevap)==1 && *cevap>='0' && *cevap<='9')
            return *cevap-'0';
        puts("Gecersiz secim. 0 ile 9 arasinda bir rakam giriniz.");
    }
}

// Sayının başında işaret, içinde en fazla bir nokta olabilir.
// En az bir rakam varsa ve metin tamamen okunmuşsa sayıya çeviririz.
double sayi_oku(void){
    char metin[100];
    for(;;){
        metin_oku(metin,sizeof(metin),0);
        int i=0, nokta=0, rakam=0;
        if(*metin=='-' || *metin=='+') i++;

        while(*(metin+i)!='\0'){
            char karakter=*(metin+i);
            if(karakter>='0' && karakter<='9') rakam++;
            else if(karakter=='.' && nokta==0) nokta++;
            else break;
            i++;
        }
        if(rakam>0 && *(metin+i)=='\0') return atof(metin);
        printf("Gecersiz sayi. Tekrar giriniz: ");
    }
}

// Tutanaktaki sonuçların aynı sütunda başlamasını sağlar.
void malzeme_yaz(const char *ad){
    printf("%s",ad);
    for(int i=(int)strlen(ad);i<10;i++)
        printf(" ");
}

// Negatif olamayacak buyuklukleri sadece ternary operator (? :) ile mutlak degere cevirir
double pozitif_yap(double deger){
    printf("%s", deger<0 ? "Negatif deger pozitife cevrildi.\n" : "");
    return (deger < 0.0) ? -deger : deger;
}

void menu_yazdir(void){
    printf("\n============== DENEY MENUSU ==============\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
    printf("==========================================\n");
}

void tutanak_baslik_yazdir(const char *muhendis_adi, const char *sicil_no, int deney_no, const char *deney_adi){
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", muhendis_adi);
    printf("Sicil No : %s\n", sicil_no);
    printf("Deney %d  : %s\n", deney_no, deney_adi);
}

// Ortak en yuksek / en dusuk bulma fonksiyonu (isaretli karsilastirma, esitlikte kucuk indis)
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis){
    *maxIndis = 0;
    *minIndis = 0;

    for(int i=1;i<n;i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void en_yuksek_en_dusuk_yazdir(const char **malzemeler, const double *sonuclar, int n, const char *birim){
    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, n, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

// 1. Isı miktarı. Sıcaklık farkının işareti ısının yönünü gösterir.
int deney1_isi_miktari(const char **malzemeler, const double *c, int n,
                       const double *m, const double *delta_t,
                       const char *muhendis_adi, const char *sicil_no){
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*delta_t);
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 1, "Isi Miktari");
    printf("Girdiler : m = %.2f kg, dT = %.2f C\n", *m, *delta_t);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : Q = %.2f J\n", *(sonuclar + i));
    }

    if (*delta_t < 0.0) {
        printf("Yorum    : dT negatif oldugu icin cisim isi verdi.\n");
    } else if (*delta_t > 0.0) {
        printf("Yorum    : dT pozitif oldugu icin cisim isi aldi.\n");
    } else {
        printf("Yorum    : Sicaklik degisimi sifir, isi alisverisi olmadi.\n");
    }

    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "J");
    free(sonuclar);
    return 1;
}

// 2. Sıcaklık değişimi. Kütle menüde sıfıra karşı kontrol edilir.
int deney2_sicaklik_degisimi(const char **malzemeler, const double *c, int n,
                             const double *Q, const double *m,
                             const char *muhendis_adi, const char *sicil_no){
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 2, "Sicaklik Degisimi");
    printf("Girdiler : Q = %.2f J, m = %.2f kg\n", *Q, *m);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : dT = %.2f C\n", *(sonuclar + i));
    }

    if (*Q < 0.0) {
        printf("Yorum    : Cisim isi verdigi icin sicaklik dustu.\n");
    } else if (*Q > 0.0) {
        printf("Yorum    : Cisim isi aldigi icin sicaklik artti.\n");
    } else {
        printf("Yorum    : Isi aktarimi olmadigi icin sicaklik degismedi.\n");
    }

    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "C");
    free(sonuclar);
    return 1;
}

// 3. Kütle. Aynı hacimdeki numunelerin yoğunluklarını kullanırız.
int deney3_kutle_olcumu(const char **malzemeler, const double *rho, int n,
                        const double *V,
                        const char *muhendis_adi, const char *sicil_no){
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        *(sonuclar + i) = (*(rho + i)) * (*V);
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 3, "Kutle Olcumu");
    printf("Girdiler : V = %.4f m^3\n", *V);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : m = %.2f kg\n", *(sonuclar + i));
    }

    printf("Yorum    : Ayni hacimde ozkutlesi buyuk malzemenin kutlesi fazladir.\n");
    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "kg");
    free(sonuclar);
    return 1;
}

// 4. Isı sığası. Önce kütleyi bulup özgül ısıyla çarparız.
int deney4_isi_sigasi(const char **malzemeler, const double *rho, const double *c, int n,
                      const double *V,
                      const char *muhendis_adi, const char *sicil_no){
    double kutle;
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        kutle = (*(rho + i)) * (*V);
        *(sonuclar + i) = kutle * (*(c + i));
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 4, "Isi Sigasi");
    printf("Girdiler : V = %.4f m^3\n", *V);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : C = %.2f J/K\n", *(sonuclar + i));
    }

    printf("Yorum    : Isi sigasi yuksek malzemenin sicakligini 1 K artirmak daha zordur.\n");
    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "J/K");
    free(sonuclar);
    return 1;
}

// 5. Boyca uzama. Farkı mm, son boyu metre cinsinden yazarız.
int deney5_boyca_uzama(const char **malzemeler, const double *alpha, int n,
                       const double *L0, const double *delta_t,
                       const char *muhendis_adi, const char *sicil_no){
    double delta_l_m, son_boy;
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        delta_l_m = (*L0) * (*(alpha + i)) * (*delta_t);
        *(sonuclar + i) = delta_l_m * 1000.0; // mm cinsinden diziye yazilir
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 5, "Boyca Uzama");
    printf("Girdiler : L0 = %.2f m, dT = %.2f C\n", *L0, *delta_t);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        delta_l_m = (*(sonuclar + i)) / 1000.0;
        son_boy = (*L0) + delta_l_m;
        malzeme_yaz(*(malzemeler + i));
        printf(" : dL = %.2f mm  |  L = %.6f m\n", *(sonuclar + i), son_boy);
    }

    if (*delta_t < 0.0) {
        printf("Yorum    : Sicaklik dustugu icin cubuklarda kisalma (buzulme) oldu.\n");
    } else if (*delta_t > 0.0) {
        printf("Yorum    : Sicaklik arttigi icin cubuklarda boyca uzama oldu.\n");
    } else {
        printf("Yorum    : Sicaklik degismedigi icin boyda degisim olmadi.\n");
    }

    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "mm");
    free(sonuclar);
    return 1;
}

// 6. Hacimce genleşme. Katılarda hacim katsayısı yaklaşık üç kat alınır.
int deney6_hacimce_genlesme(const char **malzemeler, const double *alpha, int n,
                            const double *V0, const double *delta_t,
                            const char *muhendis_adi, const char *sicil_no){
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        // 1 m^3 = 1000000 cm^3
        *(sonuclar + i) = (*V0) * (3.0 * (*(alpha + i))) * (*delta_t) * 1000000.0;
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 6, "Hacimce Genlesme");
    printf("Girdiler : V0 = %.4f m^3, dT = %.2f C\n", *V0, *delta_t);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : dV = %.2f cm^3\n", *(sonuclar + i));
    }

    if (*delta_t < 0.0) {
        printf("Yorum    : Sicaklik dustugu icin cisimlerde hacimce buzulme oldu.\n");
    } else if (*delta_t > 0.0) {
        printf("Yorum    : Sicaklik arttigi icin cisimlerde hacimce genlesme oldu.\n");
    } else {
        printf("Yorum    : Sicaklik degismedigi icin hacimde degisim olmadi.\n");
    }

    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "cm^3");
    free(sonuclar);
    return 1;
}

// 7. Isı iletimi. İki yüzeyin sıcaklık farkı akış yönünü belirler.
int deney7_isi_iletimi(const char **malzemeler, const double *k, int n,
                       const double *A, const double *d, const double *T1, const double *T2,
                       const char *muhendis_adi, const char *sicil_no){
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        *(sonuclar + i) = ((*(k + i)) * (*A) * ((*T1) - (*T2))) / (*d);
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 7, "Isi Iletimi");
    printf("Girdiler : A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C\n", *A, *d, *T1, *T2);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : P = %.2f W\n", *(sonuclar + i));
    }

    if (*T1 > *T2) {
        printf("Yorum    : Isi, T1 sicak tarafindan T2 soguk tarafina dogru iletildi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum    : T2 > T1 oldugu icin isi akisi ters yonde (negatif) gerceklesti.\n");
    } else {
        printf("Yorum    : Iki taraf ayni sicaklikta oldugu icin isi iletimi olmadi.\n");
    }

    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "W");
    free(sonuclar);
    return 1;
}

// 8. Isıtıcı süresi. Gereken enerjiyi güce bölerek saniyeyi buluruz.
int deney8_isitici_suresi(const char **malzemeler, const double *c, int n,
                          const double *m, const double *delta_t, const double *P,
                          const char *muhendis_adi, const char *sicil_no){
    int dakika;
    double kalan_saniye;
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        *(sonuclar + i) = ((*m) * (*(c + i)) * (*delta_t)) / (*P);
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 8, "Isitici Suresi");
    printf("Girdiler : m = %.2f kg, dT = %.2f C, P = %.2f W\n", *m, *delta_t, *P);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        if(*(sonuclar+i)/60.0 >= 2147483647){
            malzeme_yaz(*(malzemeler+i));
            printf(" : t = %.2f s (%.2f dakika)\n", *(sonuclar+i), *(sonuclar+i)/60);
            continue;
        }
        dakika = (int)((*(sonuclar + i)) / 60.0);
        kalan_saniye = (*(sonuclar + i)) - (dakika * 60.0);
        if(kalan_saniye>=59.995){
            dakika++;
            kalan_saniye=0;
        }
        malzeme_yaz(*(malzemeler + i));
        printf(" : t = %.2f s  (%d dk : %.2f sn)\n", *(sonuclar + i), dakika, kalan_saniye);
    }

    printf("Yorum    : Ozgul isisi yuksek malzemenin isitilma suresi daha uzundur.\n");
    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "s");
    free(sonuclar);
    return 1;
}

// 9. Isıl denge. Her cismin sıcaklığını kendi ısı sığasıyla ağırlıklandırırız.
int deney9_isil_denge(const char **malzemeler, const double *c, int n,
                      const double *m1, const double *T1, const double *m2, const double *T2,
                      const char *muhendis_adi, const char *sicil_no){
    double pay, payda;
    double *sonuclar = (double *)malloc(sizeof(double) * n);
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return 0;
    }

    for(int i=0;i<n;i++) {
        pay = ((*m1) * (*(c + i)) * (*T1)) + ((*m2) * C_SU * (*T2));
        payda = ((*m1) * (*(c + i))) + ((*m2) * C_SU);
        *(sonuclar + i) = pay / payda;
    }

    tutanak_baslik_yazdir(muhendis_adi, sicil_no, 9, "Isil Denge (Kalorimetre)");
    printf("Girdiler : m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C\n", *m1, *T1, *m2, *T2);
    printf("------------------------------------\n");

    for(int i=0;i<n;i++) {
        malzeme_yaz(*(malzemeler + i));
        printf(" : T_son = %.2f C\n", *(sonuclar + i));
    }

    if (*T1 > *T2) {
        printf("Yorum    : Malzeme isi verdi, su isi aldi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum    : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum    : Isi alisverisi olmadi.\n");
    }

    en_yuksek_en_dusuk_yazdir(malzemeler, sonuclar, n, "C");
    free(sonuclar);
    return 1;
}

// Malzeme özellikleri aynı sıradaki dizilerde tutulur.
int main(void){
    const int N = 8;

    // Paralel malzeme dizileri (struct kullanilmadan)
    const char *malzemeler[8] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    const double ozgul_isi[8] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[8] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzama_katsayisi[8] = {
        0.000023, 0.000017, 0.000012, 0.000019, 0.000014, 0.000029, 0.0000086, 0.000009
    };
    const double isi_iletkenligi[8] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendis_adi[100];
    char sicil_no[50];
    int secim;
    int yapilan_deney_sayisi = 0;

    printf("============================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SISTEMI  \n");
    printf("============================================\n");

    printf("Muhendis Adi Soyadi       : ");
    metin_oku(muhendis_adi,sizeof(muhendis_adi),1);

    printf("Laboratuvar Sicil Numarasi: ");
    metin_oku(sicil_no,sizeof(sicil_no),1);

    do {
        menu_yazdir();
        secim=secim_oku();

        // Her deney başarılıysa 1, bellek ayrılamazsa 0 döndürür.
        switch (secim) {
            case 1: {
                double m, delta_t;
                printf("\n--- Deney 1: Isi Miktari ---\n");
                printf("Cismin kutlesi m (kg)        : ");
                m=sayi_oku();
                m = pozitif_yap(m);

                printf("Sicaklik degisimi dT (C)     : ");
                delta_t=sayi_oku();

                yapilan_deney_sayisi += deney1_isi_miktari(malzemeler, ozgul_isi, N, &m, &delta_t, muhendis_adi, sicil_no);
                break;
            }
            case 2: {
                double Q, m;
                printf("\n--- Deney 2: Sicaklik Degisimi ---\n");
                printf("Cisme verilen isi Q (J)      : ");
                Q=sayi_oku();

                do {
                    printf("Cismin kutlesi m (kg)        : ");
                    m=sayi_oku();
                    m = pozitif_yap(m);
                    if (m == 0.0) {
                        printf("[UYARI] Kutle sifir olamaz (sifira bolme hatasi)! Yeniden giriniz.\n");
                    }
                } while (m == 0.0);

                yapilan_deney_sayisi += deney2_sicaklik_degisimi(malzemeler, ozgul_isi, N, &Q, &m, muhendis_adi, sicil_no);
                break;
            }
            case 3: {
                double V;
                printf("\n--- Deney 3: Kutle Olcumu ---\n");
                printf("Numunenin hacmi V (m^3)      : ");
                V=sayi_oku();
                V = pozitif_yap(V);

                yapilan_deney_sayisi += deney3_kutle_olcumu(malzemeler, ozkutle, N, &V, muhendis_adi, sicil_no);
                break;
            }
            case 4: {
                double V;
                printf("\n--- Deney 4: Isi Sigasi ---\n");
                printf("Numunenin hacmi V (m^3)      : ");
                V=sayi_oku();
                V = pozitif_yap(V);

                yapilan_deney_sayisi += deney4_isi_sigasi(malzemeler, ozkutle, ozgul_isi, N, &V, muhendis_adi, sicil_no);
                break;
            }
            case 5: {
                double L0, delta_t;
                printf("\n--- Deney 5: Boyca Uzama ---\n");
                printf("Cubugun ilk boyu L0 (m)      : ");
                L0=sayi_oku();
                L0 = pozitif_yap(L0);

                printf("Sicaklik degisimi dT (C)     : ");
                delta_t=sayi_oku();

                yapilan_deney_sayisi += deney5_boyca_uzama(malzemeler, uzama_katsayisi, N, &L0, &delta_t, muhendis_adi, sicil_no);
                break;
            }
            case 6: {
                double V0, delta_t;
                printf("\n--- Deney 6: Hacimce Genlesme ---\n");
                printf("Cismin ilk hacmi V0 (m^3)    : ");
                V0=sayi_oku();
                V0 = pozitif_yap(V0);

                printf("Sicaklik degisimi dT (C)     : ");
                delta_t=sayi_oku();

                yapilan_deney_sayisi += deney6_hacimce_genlesme(malzemeler, uzama_katsayisi, N, &V0, &delta_t, muhendis_adi, sicil_no);
                break;
            }
            case 7: {
                double A, d, T1, T2;
                printf("\n--- Deney 7: Isi Iletimi ---\n");
                printf("Levhanin alani A (m^2)       : ");
                A=sayi_oku();
                A = pozitif_yap(A);

                do {
                    printf("Levhanin kalinligi d (m)     : ");
                    d=sayi_oku();
                    d = pozitif_yap(d);
                    if (d == 0.0) {
                        printf("[UYARI] Kalinlik sifir olamaz! Yeniden giriniz.\n");
                    }
                } while (d == 0.0);

                printf("Sicak taraf sicakligi T1 (C) : ");
                T1=sayi_oku();
                printf("Soguk taraf sicakligi T2 (C) : ");
                T2=sayi_oku();

                yapilan_deney_sayisi += deney7_isi_iletimi(malzemeler, isi_iletkenligi, N, &A, &d, &T1, &T2, muhendis_adi, sicil_no);
                break;
            }
            case 8: {
                double m, delta_t, P;
                printf("\n--- Deney 8: Isitici Suresi ---\n");
                printf("Cismin kutlesi m (kg)        : ");
                m=sayi_oku();
                m = pozitif_yap(m);

                do {
                    printf("Istenen sicaklik artisi dT(C): ");
                    delta_t=sayi_oku();
                    if (delta_t < 0.0) {
                        printf("[UYARI] Isitici sogutma yapamaz, dT negatif olamaz! Yeniden giriniz.\n");
                    }
                } while (delta_t < 0.0);

                do {
                    printf("Isiticinin gucu P (W)        : ");
                    P=sayi_oku();
                    P = pozitif_yap(P);
                    if (P == 0.0) {
                        printf("[UYARI] Isitici gucu sifir olamaz! Yeniden giriniz.\n");
                    }
                } while (P == 0.0);

                yapilan_deney_sayisi += deney8_isitici_suresi(malzemeler, ozgul_isi, N, &m, &delta_t, &P, muhendis_adi, sicil_no);
                break;
            }
            case 9: {
                double m1, T1, m2, T2;
                printf("\n--- Deney 9: Isil Denge (Kalorimetre) ---\n");
                do {
                    printf("Malzeme kutlesi m1 (kg)      : ");
                    m1=sayi_oku();
                    m1 = pozitif_yap(m1);

                    printf("Su kutlesi m2 (kg)           : ");
                    m2=sayi_oku();
                    m2 = pozitif_yap(m2);

                    if (m1 == 0.0 && m2 == 0.0) {
                        printf("[UYARI] m1 ve m2 ayni anda sifir olamaz (payda sifir)! Iki degeri yeniden giriniz.\n");
                    }
                } while (m1 == 0.0 && m2 == 0.0);

                printf("Malzeme sicakligi T1 (C)     : ");
                T1=sayi_oku();
                printf("Su sicakligi T2 (C)          : ");
                T2=sayi_oku();

                yapilan_deney_sayisi += deney9_isil_denge(malzemeler, ozgul_isi, N, &m1, &T1, &m2, &T2, muhendis_adi, sicil_no);
                break;
            }
            case 0:
                printf("\n============================================\n");
                printf("               OTURUM OZETI                 \n");
                printf("============================================\n");
                printf("Muhendis             : %s\n", muhendis_adi);
                printf("Sicil No             : %s\n", sicil_no);
                printf("Yapilan Deney Sayisi : %d\n", yapilan_deney_sayisi);
                printf("Program sonlandirildi. Iyi calismalar.\n");
                break;
            default:
                break;
        }
    } while (secim != 0);

    return 0;
}
