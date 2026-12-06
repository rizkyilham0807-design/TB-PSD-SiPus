// sipus.h - definisi tipe data dan prototipe fungsi
//
// CATATAN INTEGRASI: berkas ini mengikuti kerangka pada dokumen tugas
// (Bagian 1 dan 2) ditambah blok "Tambahan Modul Buku (Mahasiswa A)".
// Bila repositori Rizky sudah punya sipus.h sendiri, cukup salin blok
// tambahan A (dan enum KriteriaUrut) ke dalamnya, jangan menimpa seluruh berkas.
#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

const int JML_KATEGORI = 5;      // Ukuran baris rekap
const int JML_BULAN    = 12;     // Ukuran kolom rekap
const int MAKS_PINJAM  = 3;      // Batas buku/anggota
const int DENDA_HARIAN = 1000;   // Rupiah per hari
const int LAMA_PINJAM  = 7;      // Hari

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
};

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;          // Format "BK-001"
    string judul;
    string penulis;
    int    kategori;      // 0..JML_KATEGORI-1
    int    tahun;
    int    stok;          // Eksemplar tersedia
    int    totalDipinjam; // Untuk statistik
};

struct Anggota {
    string id;            // Format "AG-001"
    string nama;
    string prodi;
    int    sedangPinjam;  // Maksimum MAKS_PINJAM
};

struct Transaksi {
    int     nomor;
    string  idAnggota;
    string  kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;   // Diisi saat buku kembali
    bool    selesai;
    int     denda;
};

// Pembungkus array dinamis: alamat, isi, kapasitas
struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

// ---- Modul Buku (Mahasiswa A) ----
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
void cariJudul(const DaftarBuku& d, const string& kata);
void urutkanKode(DaftarBuku& d);
int  binarySearchKode(const Buku arr[], int kiri,
                              int kanan, const string& kode);

// ---- Modul Anggota & Transaksi (Mahasiswa B) ----
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl);
int  selisihHari(const Tanggal& awal,
                 const Tanggal& akhir);
int  totalDendaRekursif(const Transaksi arr[], int n);

// ---- Modul Laporan (Mahasiswa B) ----
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b, int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);

// ======================================================================
// Tambahan Modul Buku (Mahasiswa A) - blok ini yang disalin ke sipus.h Rizky
// ======================================================================
enum KriteriaUrut { URUT_KODE, URUT_JUDUL, URUT_DIPINJAM };

bool   kodeBukuValid(const string& kode);          // format BK-xxx
string keHurufKecil(const string& s);
bool   cocokJudul(const string& judul, const string& kata);
bool   ubahBuku(DaftarBuku& d, const string& kode, const Buku& dataBaru);
void   tampilBuku(const DaftarBuku& d);
bool   terurutKode(const DaftarBuku& d);
long   urutkanSederhana(DaftarBuku& d, KriteriaUrut k); // selection sort, return jumlah perbandingan
long   urutkanMerge(DaftarBuku& d, KriteriaUrut k);     // merge sort rekursif, return jumlah perbandingan

// Menu (dipanggil dari main.cpp: case 1, 3, dan 6)
void   menuBuku(DaftarBuku& d, const DaftarTransaksi& t);
void   menuDaftarBuku(DaftarBuku& d);
void   menuCariBuku(DaftarBuku& d);

// Milik Mahasiswa B (transaksi.cpp), dipanggil menuBuku sebelum hapusBuku().
// Samakan tanda tangannya dengan kode Rizky bila berbeda.
bool   bukuMasihDipinjam(const DaftarTransaksi& t, const string& kodeBuku);

#endif
