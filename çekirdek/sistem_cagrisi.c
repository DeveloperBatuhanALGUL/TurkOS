/*
 * TurkOS - Sistem Cagrisi Kapisi / System Call Gate
 * Telif Hakki (c) 2026 Batuhan ALGUL - Tum haklari saklidir.
 * Copyright (c) 2026 Batuhan ALGUL - All rights reserved.
 */
#include "sistem_cagrisi.h"
#include "../sürücüler/görüntü.h"
#include "../bellek/sayfalama.h"
#include "denetim/denetim_otobusu.h"

#define SISTEM_CAGRISI_YAZ 0
#define DIZGI_SINIRI 256

#define SONUC_TAMAM 0x00000000u
#define SONUC_GECERSIZ_CAGRI 0xFFFFFFFFu
#define SONUC_GECERSIZ_ADRES 0xFFFFFFFEu
#define SONUC_COK_UZUN 0xFFFFFFFDu

static unsigned int kullanici_dizgisi_kopyala(char *hedef, unsigned int kaynak, unsigned int sinir)
{
    for (unsigned int i = 0; i < sinir; i++)
    {
        if (!sayfalama_kullanici_okunabilir_mi(kaynak + i, 1))
            return SONUC_GECERSIZ_ADRES;
        hedef[i] = *(const volatile char *)(kaynak + i);
        if (hedef[i] == '\0')
            return SONUC_TAMAM;
    }
    hedef[sinir - 1] = '\0';
    return SONUC_COK_UZUN;
}

static unsigned int cagri_yaz(unsigned int adres)
{
    char tampon[DIZGI_SINIRI];
    unsigned int sonuc = kullanici_dizgisi_kopyala(tampon, adres, sizeof(tampon));

    if (sonuc == SONUC_GECERSIZ_ADRES)
        denetim_olay_bildir(DENETIM_KAYNAK_SISTEM_CAGRISI, DENETIM_SEVIYE_ALARM, SISTEM_CAGRISI_YAZ, adres);
    if (sonuc != SONUC_TAMAM)
        return sonuc;

    goruntu_yaz(tampon);
    return SONUC_TAMAM;
}

unsigned int sistem_cagrisi_isleyici(unsigned int numara, unsigned int arg)
{
    switch (numara)
    {
        case SISTEM_CAGRISI_YAZ:
            return cagri_yaz(arg);
        default:
            denetim_olay_bildir(DENETIM_KAYNAK_SISTEM_CAGRISI, DENETIM_SEVIYE_SUPHELI, numara, arg);
            return SONUC_GECERSIZ_CAGRI;
    }
}
