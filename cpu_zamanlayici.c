// CPU zamanlayici odevi (FCFS, SJF, Round Robin)

#include <stdio.h>

#define MAX_SUREC 20
#define MAX_GANTT 2000

// global degiskenler (sadece bunlar global)
// gantt icin 3 dizi var, ayni indeks ayni bloga ait + 2 tane sayac
// global yaptik cunku ganttEkle, ganttYazdir ve sifirla hepsi bunlari kullaniyor
// riski: her fonksiyon bunlari bozabilir, sifirlamayi unutursak eski veriler kalir
int ganttNo[MAX_GANTT];   // 0 ise BOS, yoksa surec numarasi
int ganttBas[MAX_GANTT];  // baslangic
int ganttBit[MAX_GANTT];  // bitis
int ganttSayi = 0;        // kac blok var
int baglamSayisi = 0;     // baglam degisimi sayisi


// gantt'a blok ekler. Bir onceki surec blogundan farkliysa baglam sayacini 1 artirir.
// BOS ve ilk surec sayilmaz.
void ganttEkle(int no, int bas, int bit)
{
    int i;
    int onceki = 0;

    if (ganttSayi >= MAX_GANTT)
    {
        printf("Gantt doldu!\n");
        return;
    }

    if (no != 0)
    {
        // geriye dogru gidip BOS olmayan son blogu buluyoruz
        i = ganttSayi - 1;
        while (i >= 0 && ganttNo[i] == 0)
        {
            i--;
        }
        if (i >= 0)
        {
            onceki = ganttNo[i];
        }
        if (onceki != 0 && onceki != no)
        {
            baglamSayisi++;
        }
    }

    ganttNo[ganttSayi] = no;
    ganttBas[ganttSayi] = bas;
    ganttBit[ganttSayi] = bit;
    ganttSayi++;
}


// her algoritmadan once bunu cagiriyoruz, global degiskenleri sifirliyor.
// kalan'a cpu surelerini kopyalar, bitis'i 0 yapar.
// diziler adresle gittigi icin main'deki diziler de degisiyor
void sifirla(int cpu[], int kalan[], int bitis[], int n)
{
    int i;

    ganttSayi = 0;
    baglamSayisi = 0;

    for (i = 0; i < n; i++)
    {
        kalan[i] = cpu[i];
        bitis[i] = 0;
    }
}


// bitmemis surecler icinde en erken gelis zamanini buluyor.
// cpu bosta kalinca saati nereye goturecegimizi bilmek icin lazim.
int enErkenGelis(int gelis[], int kalan[], int n)
{
    int i;
    int enErken = -1;

    for (i = 0; i < n; i++)
    {
        if (kalan[i] > 0)
        {
            if (enErken == -1 || gelis[i] < enErken)
            {
                enErken = gelis[i];
            }
        }
    }
    return enErken;
}


// surecleri gelis zamanina gore siraliyor (esitse numarasi kucuk olan once).
// gelis dizisini bozmuyoruz, sadece indeksleri sira[] dizisine yaziyoruz.
// baloncuk siralama kullandik
void siraOlustur(int gelis[], int n, int sira[])
{
    int i, j, gecici;

    for (i = 0; i < n; i++)
    {
        sira[i] = i;
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            // sadece buyukse degistiriyoruz, esitse sira bozulmuyor
            if (gelis[sira[j]] > gelis[sira[j + 1]])
            {
                gecici = sira[j];
                sira[j] = sira[j + 1];
                sira[j + 1] = gecici;
            }
        }
    }
}


// FCFS: gelis sirasina gore herkesi sonuna kadar calistiriyor.
// kimse gelmemisse BOS blogu ekliyor.
void fcfs(int gelis[], int cpu[], int kalan[], int bitis[], int n)
{
    int sira[MAX_SUREC];
    int i, k;
    int zaman = 0;

    siraOlustur(gelis, n, sira);

    for (i = 0; i < n; i++)
    {
        k = sira[i];

        if (gelis[k] > zaman)
        {
            ganttEkle(0, zaman, gelis[k]);
            zaman = gelis[k];
        }

        ganttEkle(k + 1, zaman, zaman + cpu[k]);
        zaman = zaman + cpu[k];
        kalan[k] = 0;
        bitis[k] = zaman;
    }
}


// SJF: cpu bosalinca gelmis surecler arasindan en kisa cpu'lu olani secip sonuna kadar calistiriyor.
// esitlikte gelisi erken olan, o da esitse numarasi kucuk olan.
// gelmis surec yoksa BOS ekleyip saati ilerletiyor.
void sjf(int gelis[], int cpu[], int kalan[], int bitis[], int n)
{
    int i, secilen, sonraki;
    int zaman = 0;
    int biten = 0;

    while (biten < n)
    {
        secilen = -1;

        for (i = 0; i < n; i++)
        {
            if (kalan[i] > 0 && gelis[i] <= zaman)
            {
                if (secilen == -1)
                {
                    secilen = i;
                }
                else if (cpu[i] < cpu[secilen])
                {
                    secilen = i;
                }
                else if (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen])
                {
                    secilen = i;
                }
                // hepsi esitse numarasi kucuk olan zaten secili (i artarak gidiyor)
            }
        }

        if (secilen == -1)
        {
            // kimse gelmemis, bosta
            sonraki = enErkenGelis(gelis, kalan, n);
            ganttEkle(0, zaman, sonraki);
            zaman = sonraki;
        }
        else
        {
            ganttEkle(secilen + 1, zaman, zaman + cpu[secilen]);
            zaman = zaman + cpu[secilen];
            kalan[secilen] = 0;
            bitis[secilen] = zaman;
            biten++;
        }
    }
}


// Round Robin: P1'den Pn'ye donuyor. Sirasi gelen surec gelmis ve bitmemisse
// en fazla q kadar calisiyor, degilse atliyor.
// bir turda kimse calismadiysa BOS ekliyor, saati en erken gelise goturuyor, tur basa donuyor.
void roundRobin(int gelis[], int cpu[], int kalan[], int bitis[], int n, int q)
{
    int i, sure, sonraki, calisti;
    int zaman = 0;
    int biten = 0;

    while (biten < n)
    {
        calisti = 0;

        for (i = 0; i < n; i++)
        {
            if (kalan[i] > 0 && gelis[i] <= zaman)
            {
                if (kalan[i] < q)
                {
                    sure = kalan[i];
                }
                else
                {
                    sure = q;
                }

                ganttEkle(i + 1, zaman, zaman + sure);
                zaman = zaman + sure;
                kalan[i] = kalan[i] - sure;
                calisti = 1;

                if (kalan[i] == 0)
                {
                    bitis[i] = zaman;
                    biten++;
                }
            }
        }

        if (calisti == 0 && biten < n)
        {
            // tum turda kimse calismadi
            sonraki = enErkenGelis(gelis, kalan, n);
            ganttEkle(0, zaman, sonraki);
            zaman = sonraki;
        }
    }
}


// her surec icin donus (bitis - gelis) ve bekleme (donus - cpu) hesapliyor,
// donus[] ve bekleme[] dizilerine yaziyor.
void sonucHesapla(int gelis[], int cpu[], int bitis[], int donus[],
                  int bekleme[], int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}


// ortalama donus ve ortalama bekleme hesapliyor.
// return ile sadece 1 deger dondurebiliyoruz ama 2 tane lazim.
// o yuzden pointer kullandik, main'deki degiskenlerin icine direkt yaziyor.
void ortalamalar(int donus[], int bekleme[], int n,
                 double *ortDonus, double *ortBekleme)
{
    int i;
    int toplamDonus = 0;
    int toplamBekleme = 0;

    for (i = 0; i < n; i++)
    {
        toplamDonus = toplamDonus + donus[i];
        toplamBekleme = toplamBekleme + bekleme[i];
    }

    *ortDonus = (double)toplamDonus / n;
    *ortBekleme = (double)toplamBekleme / n;
}


// algoritma basligini yaziyor. sira static oldugu icin cagrilar arasinda silinmiyor
// (1, 2, 3 diye artiyor). Sadece bu fonksiyonun icinde gorunuyor (kapsam)
// ama program bitene kadar yasiyor (omur). Normal degisken olsa hep sifirlanirdi.
void baslikYaz(char isim[])
{
    static int sira = 0;

    sira++;
    printf("\n==============================\n");
    printf("%d. Algoritma: %s\n", sira, isim);
    printf("==============================\n");
}


// gantt semasini yaziyor, her satirda en fazla 6 blok var.
// surec blogu [P1 0-5], bosta blogu [BOS 18-20] seklinde.
void ganttYazdir()
{
    int i;

    printf("Gantt Semasi:\n");
    for (i = 0; i < ganttSayi; i++)
    {
        if (ganttNo[i] == 0)
        {
            printf("[BOS %d-%d] ", ganttBas[i], ganttBit[i]);
        }
        else
        {
            printf("[P%d %d-%d] ", ganttNo[i], ganttBas[i], ganttBit[i]);
        }

        if ((i + 1) % 6 == 0 || i == ganttSayi - 1)
        {
            printf("\n");
        }
    }
}


// sonuc tablosunu surec numarasi sirasina gore yaziyor.
void tabloYazdir(int gelis[], int cpu[], int bitis[], int donus[],
                 int bekleme[], int n)
{
    int i;

    printf("\nSonuc Tablosu:\n");
    printf("Surec  Gelis  CPU  Bitis  Donus  Bekleme\n");
    for (i = 0; i < n; i++)
    {
        printf("P%-5d %-6d %-4d %-6d %-6d %-7d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
}


// ozeti yaziyor (virgulden sonra 2 basamak). Ortalamalar degerle geliyor, kopyasi yetiyor.
// baglam sayisini globalden okuyor.
void ozetYazdir(double ortBekleme, double ortDonus)
{
    printf("\nOzet:\n");
    printf("Ortalama bekleme suresi : %.2f\n", ortBekleme);
    printf("Ortalama donus suresi   : %.2f\n", ortDonus);
    printf("Baglam degisimi sayisi  : %d\n", baglamSayisi);
}


// bir algoritma bitince butun yazdirma islerini yapiyor (baslik, gantt, tablo, ozet).
// ortalama beklemeyi karsilastirma icin sonBekleme pointer'i ile main'e veriyor.
void raporYaz(char isim[], int gelis[], int cpu[], int bitis[], int n,
              double *sonBekleme)
{
    int donus[MAX_SUREC];
    int bekleme[MAX_SUREC];
    double ortDonus, ortBekleme;

    sonucHesapla(gelis, cpu, bitis, donus, bekleme, n);
    ortalamalar(donus, bekleme, n, &ortDonus, &ortBekleme);

    baslikYaz(isim);
    ganttYazdir();
    tabloYazdir(gelis, cpu, bitis, donus, bekleme, n);
    ozetYazdir(ortBekleme, ortDonus);

    *sonBekleme = ortBekleme;
}


// 3 algoritmanin ortalama beklemesini yan yana yazip en dusuk olani soyluyor.
// esitlikte FCFS, SJF, RR sirasi. Degerler by-value geliyor.
void karsilastir(double fcfsB, double sjfB, double rrB)
{
    printf("\n==============================\n");
    printf("Karsilastirma (ortalama bekleme)\n");
    printf("==============================\n");
    printf("FCFS : %.2f    SJF : %.2f    RR : %.2f\n", fcfsB, sjfB, rrB);

    if (fcfsB <= sjfB && fcfsB <= rrB)
    {
        printf("En dusuk ortalama bekleme: FCFS (%.2f)\n", fcfsB);
    }
    else if (sjfB <= rrB)
    {
        printf("En dusuk ortalama bekleme: SJF (%.2f)\n", sjfB);
    }
    else
    {
        printf("En dusuk ortalama bekleme: Round Robin (%.2f)\n", rrB);
    }
}


// her surecin gelis ve cpu suresini klavyeden okuyor (paralel diziler).
// hatali giris olursa 0, sorun yoksa 1 donduruyor.
int sureclerOku(int gelis[], int cpu[], int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        if (scanf("%d %d", &gelis[i], &cpu[i]) != 2)
        {
            return 0;
        }
        if (gelis[i] < 0 || cpu[i] < 1)
        {
            printf("Gelis >= 0 ve CPU suresi >= 1 olmali!\n");
            return 0;
        }
    }
    return 1;
}


// program bitince pencere hemen kapanmasin diye Enter bekliyor.
// scanf'ten kalan Enter'i okumak icin 2 tane getchar var
void bekle()
{
    printf("\nCikmak icin Enter'a basin...");
    getchar();
    getchar();
}


// surecleri bir kere okuyor, FCFS, SJF ve RR'yi sirayla calistirip en sonda karsilastiriyor.
int main()
{
    int gelis[MAX_SUREC];
    int cpu[MAX_SUREC];
    int kalan[MAX_SUREC];
    int bitis[MAX_SUREC];
    int n, q;
    double fcfsBekleme, sjfBekleme, rrBekleme;

    printf("Surec sayisi (1-%d): ", MAX_SUREC);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_SUREC)
    {
        printf("Hatali surec sayisi!\n");
        bekle();
        return 1;
    }

    if (sureclerOku(gelis, cpu, n) == 0)
    {
        printf("Hatali giris!\n");
        bekle();
        return 1;
    }

    printf("Zaman dilimi (quantum): ");
    if (scanf("%d", &q) != 1 || q < 1)
    {
        printf("Hatali zaman dilimi!\n");
        bekle();
        return 1;
    }

    // FCFS
    sifirla(cpu, kalan, bitis, n);
    fcfs(gelis, cpu, kalan, bitis, n);
    raporYaz("FCFS", gelis, cpu, bitis, n, &fcfsBekleme);

    // SJF
    sifirla(cpu, kalan, bitis, n);
    sjf(gelis, cpu, kalan, bitis, n);
    raporYaz("SJF", gelis, cpu, bitis, n, &sjfBekleme);

    // Round Robin
    sifirla(cpu, kalan, bitis, n);
    roundRobin(gelis, cpu, kalan, bitis, n, q);
    raporYaz("Round Robin", gelis, cpu, bitis, n, &rrBekleme);

    karsilastir(fcfsBekleme, sjfBekleme, rrBekleme);

    bekle();
    return 0;
}
