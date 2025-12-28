#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MALZEME 100

int idler[MAX_MALZEME];
char adlar[MAX_MALZEME][50];
char turler[MAX_MALZEME][30];
int stoklar[MAX_MALZEME];

int malzemeSayisi = 0;

void menuGoster();
int secimAl();
void malzemeEkle();
void listele();
void stokSorgula();

int main() {
    int secim;

    do {
        menuGoster();
        secim = secimAl();

        switch (secim) {
            case 1:
                malzemeEkle();
                break;
            case 2:
                listele();
                break;
            case 3:
                stokSorgula();
                break;
            case 4:
                printf("Sistemden cikiliyor... Iyi gunler!\n");
                break;
            default:
                printf("Gecersiz secim! Lutfen tekrar deneyin.\n");
        }

    } while (secim != 4);

    return 0;
}

void menuGoster() {
    printf("\n====================================\n");
    printf("   LABORATUVAR ENVANTER SISTEMI\n");
    printf("====================================\n");
    printf("1. Yeni Malzeme Ekle\n");
    printf("2. Envanteri Listele\n");
    printf("3. Stok Sorgula (Ada Gore)\n");
    printf("4. Cikis\n");
    printf("====================================\n");
}

int secimAl() {
    int s;
    printf("Seciminiz (1-4): ");
    scanf("%d", &s);
    return s;
}

void malzemeEkle() {
    if (malzemeSayisi >= MAX_MALZEME) {
        printf("HATA: Depo kapasitesi dolu! Daha fazla ekleme yapilamaz.\n");
        return;
    }

    printf("\n--- YENI MALZEME EKLE ---\n");

    idler[malzemeSayisi] = malzemeSayisi + 1;

    printf("Malzeme Adi (Bosluksuz giriniz): ");
    scanf("%s", adlar[malzemeSayisi]);

    printf("Malzeme Turu (Orn: Kimyasal/Cihaz): ");
    scanf("%s", turler[malzemeSayisi]);

    printf("Stok Adedi: ");
    scanf("%d", &stoklar[malzemeSayisi]);

    if (stoklar[malzemeSayisi] < 0) {
        printf("UYARI: Stok negatif olamaz! 0 olarak ayarlandi.\n");
        stoklar[malzemeSayisi] = 0;
    }

    printf("Kayit Basarili! Atanan ID: %d\n", idler[malzemeSayisi]);
    
    malzemeSayisi++;
}

void listele() {
    printf("\n--- MEVCUT ENVANTER LISTESI ---\n");
    
    if (malzemeSayisi == 0) {
        printf("Sistemde henuz kayitli malzeme yok.\n");
        return;
    }

    printf("%-5s %-20s %-15s %-10s\n", "ID", "AD", "TUR", "STOK");
    printf("----------------------------------------------------\n");

    int i;
    for (i = 0; i < malzemeSayisi; i++) {
        printf("%-5d %-20s %-15s %-10d\n", idler[i], adlar[i], turler[i], stoklar[i]);
    }
}

void stokSorgula() {
    char aranan[50];
    int bulunduMu = 0;

    printf("\n--- STOK SORGULA ---\n");
    printf("Aranacak Malzeme Adi: ");
    scanf("%s", aranan);

    printf("\nArama Sonuclari:\n");
    
    int i;
    for (i = 0; i < malzemeSayisi; i++) {
        if (strcmp(adlar[i], aranan) == 0) {
            printf("BULUNDU -> ID: %d | Ad: %s | Stok: %d\n", idler[i], adlar[i], stoklar[i]);
            bulunduMu = 1;
        }
    }

    if (bulunduMu == 0) {
        printf("Aradiginiz isimde bir malzeme bulunamadi.\n");
    }
}