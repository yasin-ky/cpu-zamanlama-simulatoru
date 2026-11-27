# CPU Zamanlama Simülatörü

C dilinde yazdığımız, **FCFS**, **SJF** ve **Round Robin** CPU zamanlama algoritmalarını simüle eden bir konsol programı. Süreçleri bir kere giriyoruz, program aynı veriyle üç algoritmayı da sırayla çalıştırıp sonuçları karşılaştırıyor.

## Grup Üyeleri

- Yasin KAYA
- Tuğra Berke DURGUT

## Programın Yaptıkları

- Her süreç için geliş zamanı ve CPU süresini alır (en fazla 20 süreç).
- Round Robin için zaman dilimini (quantum) alır.
- Her algoritma için Gantt şemasını yazar, her satırda en fazla 6 blok olur.
- Sonuç tablosunda her sürecin bitiş, dönüş ve bekleme süresini gösterir.
- Ortalama bekleme süresini, ortalama dönüş süresini ve bağlam değişimi sayısını hesaplar.
- CPU'da çalışacak süreç yoksa Gantt'a `BOS` bloğu ekler.
- En sonda üç algoritmanın ortalama bekleme süresini karşılaştırıp en düşük olanı söyler.

## Hesaplama Kuralları

- Dönüş süresi = bitiş - geliş
- Bekleme süresi = dönüş - CPU süresi
- Bağlam değişimi: bir süreç bloğu, kendinden önceki son süreç bloğundan farklıysa sayılır. İlk süreç ve `BOS` blokları sayılmaz.
- Süreç numarası = girilme sırası (P1, P2, ...).
- Karşılaştırmada ortalama bekleme eşitse sırayla FCFS, SJF, Round Robin seçilir.

## Derleme ve Çalıştırma

Bilgisayarda `gcc` kurulu olmalı.

```
gcc cpu_zamanlayici.c -o cpu_zamanlayici
```

Windows'ta çalıştırmak için:

```
.\cpu_zamanlayici
```

Linux ve Mac'te:

```
./cpu_zamanlayici
```

## Giriş Formatı

Program sırayla şunları soruyor:

1. Süreç sayısı (1-20)
2. Her süreç için `gelis cpu` (arada boşluk olacak, virgül olmaz)
3. Zaman dilimi (quantum)

Geliş zamanı 0 veya daha büyük, CPU süresi ve quantum en az 1 olmalı. Hatalı girişte program hata yazıp kapanıyor.

## Örnek

Giriş:

```
4
0 5
2 3
20 4
3 1
2
```

Çıktının özeti (her algoritmanın Gantt şeması ve sonuçları):

```
FCFS
[P1 0-5] [P2 5-8] [P4 8-9] [BOS 9-20] [P3 20-24]
Ortalama bekleme: 2.00   Ortalama dönüş: 5.25   Bağlam değişimi: 3

SJF
[P1 0-5] [P4 5-6] [P2 6-9] [BOS 9-20] [P3 20-24]
Ortalama bekleme: 1.50   Ortalama dönüş: 4.75   Bağlam değişimi: 3

Round Robin (q = 2)
[P1 0-2] [P2 2-4] [P4 4-5] [P1 5-7] [P2 7-8] [P1 8-9]
[BOS 9-20] [P3 20-22] [P3 22-24]
Ortalama bekleme: 2.00   Ortalama dönüş: 5.25   Bağlam değişimi: 6

Karşılaştırma
FCFS : 2.00    SJF : 1.50    RR : 2.00
En düşük ortalama bekleme: SJF (1.50)
```

## Kodla İlgili Notlar

- Sadece `stdio.h` kullanıldı. `struct`, `malloc` ve `free` yok.
- Global değişkenler sadece Gantt için: `ganttNo`, `ganttBas`, `ganttBit` dizileri ve `ganttSayi`, `baglamSayisi` sayaçları.
- Süreç bilgileri paralel dizilerde tutuluyor (`gelis`, `cpu`, `kalan`, `bitis`). Aynı indeks aynı sürece ait.
- Her algoritmadan önce `sifirla` çağrılıyor, böylece bir algoritmanın verisi diğerine karışmıyor.
- `ortalamalar` fonksiyonu iki sonucu pointer parametrelerle döndürüyor, çünkü `return` ile sadece tek değer dönebilir.
- `baslikYaz` içinde `static` değişken var, algoritma sırasını (1, 2, 3) saymak için kullanıldı.

