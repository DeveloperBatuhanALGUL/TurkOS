#include "testler.h"
#include "../sürücüler/görüntü.h"

#ifdef TURKOS_TEST_SISTEM_CAGRISI
extern unsigned char kullanici_yigini[];
extern char kullanici_veri_sonu[];
extern unsigned int __stack_chk_guard;

static unsigned int cagri(unsigned int numara, unsigned int arg)
{
    unsigned int sonuc;

    __asm__ volatile ("int $0x80" : "=a"(sonuc) : "a"(numara), "b"(arg) : "memory");
    return sonuc;
}

static void sonuc_yaz(const char *ad, unsigned int sonuc)
{
    goruntu_yaz(ad);
    goruntu_yaz_hex(sonuc);
    goruntu_yaz("\n");
}

static void sistem_cagrisi_testi(void)
{
    static const char mesaj[] = "TEST: kullanici alanindan yazildi\n";
    char *sinir = kullanici_veri_sonu - 4;

    for (unsigned int i = 0; i < sizeof(mesaj); i++)
        kullanici_yigini[i] = mesaj[i];
    sonuc_yaz("TEST: gecerli adres sonucu ", cagri(0, (unsigned int)kullanici_yigini));
    sonuc_yaz("TEST: cekirdek adresi sonucu ", cagri(0, (unsigned int)&__stack_chk_guard));
    for (unsigned int i = 0; i < 300; i++)
        kullanici_yigini[i] = 'A';
    sonuc_yaz("TEST: sonsuz dizgi sonucu ", cagri(0, (unsigned int)kullanici_yigini));
    for (unsigned int i = 0; i < 4; i++)
        sinir[i] = 'B';
    sonuc_yaz("TEST: sinir asimi sonucu ", cagri(0, (unsigned int)sinir));
    sonuc_yaz("TEST: bilinmeyen cagri sonucu ", cagri(99, 0));
}
#endif

void testler_calistir(void)
{
#ifdef TURKOS_TEST_SISTEM_CAGRISI
    sistem_cagrisi_testi();
#endif
}
