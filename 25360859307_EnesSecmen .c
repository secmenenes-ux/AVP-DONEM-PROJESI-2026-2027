/*
 * Algoritmalar ve Programlama Donem Projesi (2026-2027 Guz)
 * Isil Deney Simulasyonu - Enes Secmen 25360859307
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0   // suyun ozgul isisi (J/kg.K)

// Malzeme isimleri ve ozellikleri (ayni indis ayni malzeme)
// 0: Aluminyum, 1: Bakir, 2: Demir, 3: Gumus, 4: Altin, 5: Kursun, 6: Titanyum, 7: Cam
const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
const double ozgul_isi[8]  = {900, 385, 450, 235, 129, 128, 523, 840};                   // J/kg.K
const double ozkutle[8]    = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};        // kg/m^3
const double alfa[8]       = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};  // 1/K
const double iletkenlik[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};                      // W/m.K

// --- YARDIMCI FONKSIYONLAR ---

// Tutanak basligi
void tutanak_basligi(char *isim, char *sicil) {
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", sicil);
}

// En buyuk ve en kucuk sonucu veren malzemenin indisini bulur
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}

// En yuksek ve en dusuk satirlarini yazar
void en_yuksek_dusuk_yazdir(const char **adlar, double *sonuc, char *birim) {
    int maxI, minI;
    enBuyukEnKucuk(sonuc, MALZEME_SAYISI, &maxI, &minI);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(adlar + maxI), *(sonuc + maxI), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(adlar + minI), *(sonuc + minI), birim);
}

// Sonuclari alt alta yazar
void sonuclari_yazdir(const char **adlar, double *sonuc, char *sembol, char *birim) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: %s = %.2f %s\n", *(adlar + i), sembol, *(sonuc + i), birim);
    }
    en_yuksek_dusuk_yazdir(adlar, sonuc, birim);
}

// --- HESAPLAMA FONKSIYONLARI ---
// diziler ve girilen degerler pointer olarak geliyor, sonuc diziye yaziliyor

void isi_miktari_hesapla(const double *c, double *m, double *dT, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *m * *(c + i) * *dT;
}

void sicaklik_degisimi_hesapla(const double *c, double *Q, double *m, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *Q / (*m * *(c + i));
}

void kutle_hesapla(const double *ro, double *V, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *(ro + i) * *V;
}

void isi_sigasi_hesapla(const double *ro, const double *c, double *V, double *sonuc) {
    int i;
    double kutle;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        kutle = *(ro + i) * *V;          // once kutle bulunuyor
        *(sonuc + i) = kutle * *(c + i); // sonra isi sigasi
    }
}

void boyca_uzama_hesapla(const double *a, double *L0, double *dT, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *L0 * *(a + i) * *dT * 1000;   // mm cinsinden
}

void hacimce_genlesme_hesapla(const double *a, double *V0, double *dT, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *V0 * 3 * *(a + i) * *dT * 1000000;   // cm^3 cinsinden
}

void isi_iletimi_hesapla(const double *k, double *A, double *d, double *T1, double *T2, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *(k + i) * *A * (*T1 - *T2) / *d;
}

void isitici_suresi_hesapla(const double *c, double *m, double *dT, double *P, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = *m * *(c + i) * *dT / *P;
}

void isil_denge_hesapla(const double *c, double *m1, double *T1, double *m2, double *T2, double *sonuc) {
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuc + i) = (*m1 * *(c + i) * *T1 + *m2 * C_SU * *T2) / (*m1 * *(c + i) + *m2 * C_SU);
}

// --- DENEY FONKSIYONLARI ---

// 1. Isi miktari deneyi
void isi_miktari(const char **adlar, const double *c, char *isim, char *sicil) {
    double m, dT;
    double *sonuc;

    printf("Cismin kutlesini giriniz (m) [kg]: ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;
    printf("Sicaklik degisimini giriniz (dT) [C]: ");
    scanf("%lf", &dT);

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    isi_miktari_hesapla(c, &m, &dT, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "Q", "J");
    if (dT < 0)
        printf("Yorum     : dT negatif oldugu icin cisim isi verdi.\n");
    else
        printf("Yorum     : Cisim isi aldi. Ozgul isisi buyuk olan daha cok isi alir.\n");

    free(sonuc);
}

// 2. Sicaklik degisimi deneyi
void sicaklik_degisimi(const char **adlar, const double *c, char *isim, char *sicil) {
    double Q, m;
    double *sonuc;

    printf("Cisme verilen isiyi giriniz (Q) [J]: ");
    scanf("%lf", &Q);
    printf("Cismin kutlesini giriniz (m) [kg]: ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;
    while (m == 0) {
        printf("Kutle sifir olamaz! Tekrar giriniz (m) [kg]: ");
        scanf("%lf", &m);
        m = (m < 0) ? -m : m;
    }

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    sicaklik_degisimi_hesapla(c, &Q, &m, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "dT", "C");
    printf("Yorum     : Ozgul isisi kucuk olan malzeme ayni isiyla daha cok isinir.\n");

    free(sonuc);
}

// 3. Kutle olcum deneyi
void kutle_olcum(const char **adlar, const double *ro, char *isim, char *sicil) {
    double V;
    double *sonuc;

    printf("Numunenin hacmini giriniz (V) [m^3]: ");
    scanf("%lf", &V);
    V = (V < 0) ? -V : V;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    kutle_hesapla(ro, &V, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 3 : Kutle Olcumu (V = %g m^3)\n", V);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "m", "kg");
    printf("Yorum     : Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");

    free(sonuc);
}

// 4. Isi sigasi deneyi (ozkutle ve ozgul isi dizileri birlikte)
void isi_sigasi(const char **adlar, const double *ro, const double *c, char *isim, char *sicil) {
    double V;
    double *sonuc;

    printf("Numunenin hacmini giriniz (V) [m^3]: ");
    scanf("%lf", &V);
    V = (V < 0) ? -V : V;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    isi_sigasi_hesapla(ro, c, &V, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 4 : Isi Sigasi (V = %g m^3)\n", V);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "C", "J/K");
    printf("Yorum     : Isi sigasi buyuk olani 1 K isitmak icin daha cok enerji gerekir.\n");

    free(sonuc);
}

// 5. Boyca uzama deneyi
void boyca_uzama(const char **adlar, const double *a, char *isim, char *sicil) {
    double L0, dT;
    double *sonuc;
    int i;

    printf("Cubugun ilk boyunu giriniz (L0) [m]: ");
    scanf("%lf", &L0);
    L0 = (L0 < 0) ? -L0 : L0;
    printf("Sicaklik degisimini giriniz (dT) [C]: ");
    scanf("%lf", &dT);

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    boyca_uzama_hesapla(a, &L0, &dT, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 5 : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", L0, dT);
    printf("------------------------------------\n");
    // son boyu da yazmak gerektigi icin burada ayri dongu var
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: dL = %.2f mm, L = %.6f m\n", *(adlar + i), *(sonuc + i), L0 + *(sonuc + i) / 1000);
    }
    en_yuksek_dusuk_yazdir(adlar, sonuc, "mm");
    printf("Yorum     : Alfa katsayisi buyuk olan malzeme daha cok uzar.\n");

    free(sonuc);
}

// 6. Hacimce genlesme deneyi
void hacimce_genlesme(const char **adlar, const double *a, char *isim, char *sicil) {
    double V0, dT;
    double *sonuc;

    printf("Cismin ilk hacmini giriniz (V0) [m^3]: ");
    scanf("%lf", &V0);
    V0 = (V0 < 0) ? -V0 : V0;
    printf("Sicaklik degisimini giriniz (dT) [C]: ");
    scanf("%lf", &dT);

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    hacimce_genlesme_hesapla(a, &V0, &dT, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 6 : Hacimce Genlesme (V0 = %g m^3, dT = %.2f C)\n", V0, dT);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "dV", "cm^3");
    printf("Yorum     : Katsayi 3*alfa oldugu icin siralama boyca uzama ile aynidir.\n");

    free(sonuc);
}

// 7. Isi iletimi deneyi
void isi_iletimi(const char **adlar, const double *k, char *isim, char *sicil) {
    double A, d, T1, T2;
    double *sonuc;

    printf("Levhanin alanini giriniz (A) [m^2]: ");
    scanf("%lf", &A);
    A = (A < 0) ? -A : A;
    printf("Levhanin kalinligini giriniz (d) [m]: ");
    scanf("%lf", &d);
    d = (d < 0) ? -d : d;
    while (d == 0) {
        printf("Kalinlik sifir olamaz! Tekrar giriniz (d) [m]: ");
        scanf("%lf", &d);
        d = (d < 0) ? -d : d;
    }
    printf("Sicak tarafin sicakligini giriniz (T1) [C]: ");
    scanf("%lf", &T1);
    printf("Soguk tarafin sicakligini giriniz (T2) [C]: ");
    scanf("%lf", &T2);

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    isi_iletimi_hesapla(k, &A, &d, &T1, &T2, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 7 : Isi Iletimi (A = %g m^2, d = %g m, T1 = %.2f C, T2 = %.2f C)\n", A, d, T1, T2);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "P", "W");
    if (T1 < T2)
        printf("Yorum     : T2 daha sicak, isi ters yonde aktigi icin sonuclar negatif.\n");
    else
        printf("Yorum     : Isi iletkenligi buyuk olan malzemeden daha cok isi gecer.\n");

    free(sonuc);
}

// 8. Isitici suresi deneyi
void isitici_suresi(const char **adlar, const double *c, char *isim, char *sicil) {
    double m, dT, P;
    double *sonuc;
    int i, toplam_sn;

    printf("Cismin kutlesini giriniz (m) [kg]: ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;
    printf("Istenen sicaklik artisini giriniz (dT) [C]: ");
    scanf("%lf", &dT);
    while (dT < 0) {
        printf("Isitici sogutma yapamaz! dT negatif olamaz, tekrar giriniz: ");
        scanf("%lf", &dT);
    }
    printf("Isiticinin gucunu giriniz (P) [W]: ");
    scanf("%lf", &P);
    P = (P < 0) ? -P : P;
    while (P == 0) {
        printf("Guc sifir olamaz! Tekrar giriniz (P) [W]: ");
        scanf("%lf", &P);
        P = (P < 0) ? -P : P;
    }

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    isitici_suresi_hesapla(c, &m, &dT, &P, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dT, P);
    printf("------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        toplam_sn = (int)(*(sonuc + i) + 0.5);   // en yakin saniyeye yuvarla
        printf("%-10s: t = %.2f s (%d dk : %d sn)\n", *(adlar + i), *(sonuc + i), toplam_sn / 60, toplam_sn % 60);
    }
    en_yuksek_dusuk_yazdir(adlar, sonuc, "s");
    printf("Yorum     : Ozgul isisi buyuk olan malzemeyi isitmak daha uzun surer.\n");

    free(sonuc);
}

// 9. Isil denge (kalorimetre) deneyi
void isil_denge(const char **adlar, const double *c, char *isim, char *sicil) {
    double m1, T1, m2, T2;
    double *sonuc;

    printf("Malzemenin kutlesini giriniz (m1) [kg]: ");
    scanf("%lf", &m1);
    m1 = (m1 < 0) ? -m1 : m1;
    printf("Malzemenin sicakligini giriniz (T1) [C]: ");
    scanf("%lf", &T1);
    printf("Suyun kutlesini giriniz (m2) [kg]: ");
    scanf("%lf", &m2);
    m2 = (m2 < 0) ? -m2 : m2;
    printf("Suyun sicakligini giriniz (T2) [C]: ");
    scanf("%lf", &T2);
    while (m1 == 0 && m2 == 0) {
        printf("m1 ve m2 ayni anda sifir olamaz! Tekrar giriniz.\n");
        printf("Malzemenin kutlesi (m1) [kg]: ");
        scanf("%lf", &m1);
        m1 = (m1 < 0) ? -m1 : m1;
        printf("Suyun kutlesi (m2) [kg]: ");
        scanf("%lf", &m2);
        m2 = (m2 < 0) ? -m2 : m2;
    }

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    isil_denge_hesapla(c, &m1, &T1, &m2, &T2, sonuc);

    tutanak_basligi(isim, sicil);
    printf("Deney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", m1, T1, m2, T2);
    printf("------------------------------------\n");
    sonuclari_yazdir(adlar, sonuc, "T_son", "C");
    if (T1 > T2)
        printf("Yorum     : Malzeme isi verdi, su isi aldi.\n");
    else if (T1 < T2)
        printf("Yorum     : Malzeme isi aldi, su isi verdi.\n");
    else
        printf("Yorum     : Isi alisverisi olmadi.\n");

    free(sonuc);
}

int main() {
    char isim[50];
    char sicil[20];
    int secim;
    int deney_sayisi = 0;

    printf("Lutfen adinizi ve soyadinizi giriniz: ");
    fgets(isim, 50, stdin);
    *(isim + strcspn(isim, "\n")) = 0;

    printf("Laboratuvar sicil numaranizi giriniz: ");
    fgets(sicil, 20, stdin);
    *(sicil + strcspn(sicil, "\n")) = 0;

    printf("\nHosgeldiniz Sayin %s, Isil Deney Simulasyonuna Basliyoruz.\n", isim);

    while (1) {
        printf("\n------------------------------------\n");
        printf("DENEY MENUSU:\n");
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
        printf("------------------------------------\n");
        printf("Lutfen yapmak istediginiz deneyi seciniz: ");

        // menu disi secimde tekrar istiyoruz
        while (scanf("%d", &secim) != 1 || secim < 0 || secim > 9) {
            while (getchar() != '\n');   // hatali girisi temizle
            printf("Gecersiz secim! Lutfen 0-9 arasinda bir sayi giriniz: ");
        }

        if (secim == 0) {
            break;
        }

        switch (secim) {
            case 1: isi_miktari(malzemeler, ozgul_isi, isim, sicil); break;
            case 2: sicaklik_degisimi(malzemeler, ozgul_isi, isim, sicil); break;
            case 3: kutle_olcum(malzemeler, ozkutle, isim, sicil); break;
            case 4: isi_sigasi(malzemeler, ozkutle, ozgul_isi, isim, sicil); break;
            case 5: boyca_uzama(malzemeler, alfa, isim, sicil); break;
            case 6: hacimce_genlesme(malzemeler, alfa, isim, sicil); break;
            case 7: isi_iletimi(malzemeler, iletkenlik, isim, sicil); break;
            case 8: isitici_suresi(malzemeler, ozgul_isi, isim, sicil); break;
            case 9: isil_denge(malzemeler, ozgul_isi, isim, sicil); break;
        }
        deney_sayisi++;
    }

    printf("\n========== OTURUM OZETI ==========\n");
    printf("Muhendis : %s (Sicil No: %s)\n", isim, sicil);
    printf("Bu oturumda yapilan deney sayisi: %d\n", deney_sayisi);
    printf("Simulasyon sonlandiriliyor. Iyi calismalar Sayin %s.\n", isim);

    return 0;
}
