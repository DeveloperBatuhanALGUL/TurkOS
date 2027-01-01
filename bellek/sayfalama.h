#ifndef SAYFALAMA_H
#define SAYFALAMA_H

void sayfalama_baslat(void);
int sayfalama_nx_etkin(void);
int sayfalama_koruma_sayfasi_kur(unsigned int adres);
int sayfalama_koruma_sayfasi_mi(unsigned int adres);
int sayfalama_kullanici_okunabilir_mi(unsigned int adres, unsigned int uzunluk);
int sayfalama_kullanici_yazilabilir_mi(unsigned int adres, unsigned int uzunluk);

#endif
