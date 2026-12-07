<div align="center">

<pre>
 ____   _  ____
/ ___| (_)|  _ \  _   _  ___
\___ \ | || |_) || | | |/ __|
 ___) || ||  __/ | |_| |\__ \
|____/ |_||_|     \__,_||___/
</pre>

**Sistem Peminjaman Perpustakaan Mini, ditulis dengan C++17 dan struktur data buatan sendiri.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Kompilasi](https://img.shields.io/badge/kompilasi-0%20warning-2ea44f)
![Tes](https://img.shields.io/badge/tes-97%20lulus-2ea44f)
![Memori](https://img.shields.io/badge/AddressSanitizer-bersih-2ea44f)
![Unud](https://img.shields.io/badge/Universitas%20Udayana-Teknologi%20Informasi-b8860b)

</div>

---

SiPus adalah aplikasi konsol berbasis menu untuk mengelola buku, anggota, serta peminjaman dan pengembalian di perpustakaan program studi. Proyek ini adalah Tugas Besar mata kuliah Pemrograman dan Struktur Data (Kelompok 5, Kelas B), Program Studi Teknologi Informasi, Universitas Udayana.

Aturannya satu: struktur data inti dibangun sendiri. Tidak ada `std::vector`, `std::list`, `std::map`, atau `std::sort`. Semuanya array dinamis dengan `new[]` dan `delete[]`.

## Sekilas

Cuplikan keluaran asli program saat validasi dan laporan rekap berjalan:

```text
>> Ditolak: anggota sudah meminjam 3 buku (batas maksimum).
>> Ditolak: stok buku BK-002 habis.
>> Anggota AG-009 tidak ditemukan.
! Tanggal tidak valid. Contoh format: 3 11 2026
>> Berhasil. Dikembalikan tepat waktu, tidak ada denda.
>> Berhasil. Terlambat 5 hari, denda Rp5.000.

Kategori     Jan Feb ... Okt Nov Des Total
Pemrograman    0   0 ...   0   3   0     3
Basis Data     0   0 ...   0   1   0     1
Jaringan       0   0 ...   0   1   0     1
Total          0   0 ...   0   5   0     5
>> Kategori terpopuler: Pemrograman
```

## Fitur

| Kode | Fitur | Konsep yang dipakai | Pengerjaan |
| --- | --- | --- | --- |
| F1 | Tambah, ubah, hapus, dan tampil buku | array of struct dinamis, pembesaran kapasitas otomatis | Mahasiswa A |
| F2 | Kelola anggota | array of struct dinamis, validasi ID | Mahasiswa B |
| F3 | Pinjam buku | pointer dan reference, validasi stok dan batas pinjam | Mahasiswa B |
| F4 | Kembalikan buku, hitung telat dan denda | struct bersarang `Tanggal` | Mahasiswa B |
| F5 | Cari buku berdasarkan kode dan potongan judul | binary search rekursif, `std::string` | Mahasiswa A |
| F6 | Urutkan berdasarkan kode, judul, atau jumlah dipinjam | selection sort manual, merge sort rekursif | Mahasiswa A |
| F7 | Rekap kategori × bulan | array 2D `rekap[5][12]` | Mahasiswa B |
| F8 | Total denda dan riwayat transaksi anggota | rekursi pada array of struct | Mahasiswa B |

Selain F1 sampai F8, ada merge sort rekursif yang menghitung jumlah perbandingannya. Menu Daftar Buku bisa membandingkannya dengan selection sort pada salinan data yang sama. Pada 500 buku acak, selection sort memakai 124.750 perbandingan dan merge sort 3.851.

## Aturan perpustakaan

| Aturan | Nilai |
| --- | --- |
| Format kode buku dan ID anggota | `BK-xxx` dan `AG-xxx`, harus unik |
| Batas pinjam | 3 buku per anggota |
| Syarat pinjam | stok buku lebih dari 0 |
| Lama pinjam | 7 hari |
| Denda | Rp1.000 per hari keterlambatan |
| Hapus buku | ditolak selama buku masih dipinjam |

Semua nilai ada sebagai konstanta di `kode/sipus.h`.

## Menjalankan

Butuh compiler dengan dukungan C++17 (dikembangkan dengan GCC 13.3).

```bash
g++ -std=c++17 -Wall -Wextra -Ikode kode/main.cpp kode/buku.cpp kode/anggota.cpp \
    kode/transaksi.cpp kode/laporan.cpp kode/menu_transaksi.cpp kode/util.cpp -o sipus

./sipus
```

Kompilasi harus selesai tanpa error dan tanpa warning. Perintah yang sama tersedia di `Makefile`.

## Pengujian

Pengujian memakai pola `cek(kondisi, nama)` dan mencetak `[LULUS]` atau `[GAGAL]` untuk tiap kasus.

```bash
# pengujian gabungan (97 kasus, F1 sampai F8 dan kasus batas)
g++ -std=c++17 -Wall -Wextra -Ikode kode/uji.cpp kode/buku.cpp kode/anggota.cpp \
    kode/transaksi.cpp kode/laporan.cpp kode/menu_transaksi.cpp kode/util.cpp -o uji
./uji

# pengujian khusus modul buku (60 kasus, termasuk menu dengan masukan tersimulasi)
g++ -std=c++17 -Wall -Wextra -Ikode kode/buku.cpp kode/uji_buku.cpp -o uji_buku
./uji_buku
```

Pemeriksaan memori:

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -Ikode kode/buku.cpp kode/uji_buku.cpp -o uji_asan
./uji_asan

g++ -std=c++17 -g -Ikode kode/buku.cpp kode/uji_buku.cpp -o uji_vg
valgrind --leak-check=full ./uji_vg
```

Hasil yang sudah direkam ada di folder [`bukti/`](bukti/): 60 kasus lulus, nol error AddressSanitizer dan UBSan, dan Valgrind melaporkan semua blok heap sudah dibebaskan.

## Struktur proyek

```text
.
├── kode/
│   ├── sipus.h              konstanta, struct, dan prototipe fungsi
│   ├── main.cpp             menu utama
│   ├── buku.cpp             F1, F5, F6, menu buku, merge sort
│   ├── anggota.cpp          F2
│   ├── transaksi.cpp        F3, F4, F8, tanggal
│   ├── laporan.cpp          F7
│   ├── menu_transaksi.cpp   menu modul transaksi
│   ├── util.cpp             pembacaan masukan tervalidasi
│   ├── uji.cpp              pengujian gabungan
│   └── uji_buku.cpp         pengujian modul buku
├── bukti/                   keluaran uji, AddressSanitizer, Valgrind
├── Makefile
└── README.md
```

## Catatan rancangan

- **Array dinamis.** `DaftarBuku`, `DaftarAnggota`, dan `DaftarTransaksi` masing-masing membungkus pointer, jumlah isi, dan kapasitas. Saat penuh, array baru dialokasikan, isinya disalin, lalu array lama dilepas.
- **Binary search rekursif.** `binarySearchKode()` punya dua kasus dasar: ketemu, atau rentang habis (`kiri > kanan`) dan hasilnya -1. Menu pencarian mengurutkan data dulu kalau belum terurut menurut kode.
- **Pengurutan menukar record utuh.** Yang ditukar seluruh `Buku`, bukan hanya kodenya, supaya judul, stok, dan jumlah dipinjam tetap menempel pada kode yang sama.
- **`const` pada fungsi baca-saja.** Fungsi yang hanya menampilkan atau menghitung menerima `const` reference.
- **Masukan divalidasi.** Masukan yang salah diulang, dan masukan yang habis menghentikan menu alih-alih mengulang tanpa akhir.

## Tim

| Peran | Nama | NIM |
| --- | --- | --- |
| Mahasiswa A, Modul Data | Keykadelio Soewardana | 260530911036 |
| Mahasiswa B, Modul Transaksi | Rizky Ilham Wicaksono | 260530911154 |

Dosen pengampu: I Made Sunia Raharja, S.Kom., M.Cs.

## Catatan

Alat bantu AI (Claude, Anthropic) dipakai sebagai sarana belajar dan penyusun draf kode, sesuai yang tertulis di laporan.
