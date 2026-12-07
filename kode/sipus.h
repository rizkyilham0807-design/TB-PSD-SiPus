// sipus.h - definisi tipe data dan prototipe fungsi SiPus
#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

const int JML_KATEGORI = 5;      // Ukuran baris rekap
const int JML_BULAN    = 12;     // Ukuran kolom rekap
const int MAKS_PINJAM  = 3;      // Batas buku/anggota
const int DENDA_HARIAN = 1000;   // Rupiah per hari
const int LAMA_PINJAM  = 7;      // Hari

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

// Nama kategori buku (indeks 0..JML_KATEGORI-1), didefinisikan di laporan.cpp
extern const string NAMA_KATEGORI[JML_KATEGORI];

// =====================================================================
// ---- Modul Buku (Mahasiswa A) ----
// =====================================================================
// -- F1: kelola buku (buku.cpp) --
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool kodeBukuValid(const string& kode);                // "BK-" + 3 digit
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judulBaru,
              const string& penulisBaru, int kategoriBaru, int tahunBaru);
bool tambahStok(DaftarBuku& d, const string& kode, int jumlah);
bool hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
void tampilBuku(const DaftarBuku& d);                  // tabel

// -- F5: pencarian (buku.cpp) --
void cariJudul(const DaftarBuku& d, const string& kata);   // tidak peka huruf besar/kecil
int  binarySearchKode(const Buku arr[], int kiri,
                      int kanan, const string& kode);      // rekursif; array harus terurut

// -- F6: pengurutan manual, bukan std::sort (buku.cpp) --
void urutkanKode(DaftarBuku& d);                       // insertion sort, menaik
void urutkanJudul(DaftarBuku& d);                      // selection sort, tidak peka huruf besar/kecil
int  urutkanDipinjam(DaftarBuku& d);                   // merge sort rekursif, terbanyak dulu;
                                                       // mengembalikan jumlah perbandingan
int  urutkanDipinjamSederhana(DaftarBuku& d);          // insertion sort, hasil sama; jumlah perbandingan

// Antarmuka menu milik modul buku (dipanggil dari main.cpp)
// menuBuku menerima daftar transaksi agar penghapusan buku yang masih
// dipinjam dapat ditolak (aturan bisnis) lewat bukuMasihDipinjam().
void menuBuku(DaftarBuku& d, const DaftarTransaksi& t);   // menu 1
void menuDaftarBuku(DaftarBuku& d);                       // menu 3 (tampil + urutkan)
void menuCariBuku(DaftarBuku& d);                         // menu 6

// =====================================================================
// ---- Modul Anggota & Transaksi (Mahasiswa B) ----
// =====================================================================

// -- F2: Anggota (anggota.cpp) --
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool idAnggotaValid(const string& id);                 // "AG-" + 3 digit
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

// -- Tanggal (transaksi.cpp) --
bool    tanggalValid(const Tanggal& t);
int     hariKeAngka(const Tanggal& t);   // nomor hari absolut (epoch 1970-01-01)
Tanggal angkaKeTanggal(int hari);
Tanggal tambahHari(const Tanggal& t, int jumlah);
string  formatTanggal(const Tanggal& t); // "dd/mm/yyyy"
string  formatRupiah(int jumlah);        // 5000 -> "Rp5.000"

// -- F3, F4: Transaksi (transaksi.cpp) --
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
Transaksi* cariTransaksi(DaftarTransaksi& d, int nomor);
// 'pesan' (opsional) diisi alasan berhasil/gagal untuk ditampilkan menu
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl,
                string* pesan = nullptr);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl, string* pesan = nullptr);
int  selisihHari(const Tanggal& awal,
                 const Tanggal& akhir);
// Parameter keluaran: hariTerlambat dan denda
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTerlambat, int& denda);

// True bila ada transaksi yang belum selesai untuk buku tsb (dipakai modul buku
// untuk menolak penghapusan buku yang masih dipinjam).
bool bukuMasihDipinjam(const DaftarTransaksi& t, const string& kode);

// -- F8: fungsi rekursif pada array of struct (transaksi.cpp) --
int totalDendaRekursif(const Transaksi arr[], int n);
// Mencetak riwayat transaksi anggota (urut dari yang tertua) dan
// mengembalikan banyaknya transaksi milik anggota tersebut.
int riwayatRekursif(const Transaksi arr[], int n, const string& idAg);

// Antarmuka menu (menu_transaksi.cpp), dipanggil dari main.cpp
void menuAnggota(DaftarAnggota& a);                                   // menu 2
void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a); // menu 4
void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);// menu 5
void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b);      // menu 7
void menuDenda(const DaftarTransaksi& t, const DaftarAnggota& a);     // menu 8

// -- F7: Laporan (laporan.cpp) --
// tahun = 0 -> semua tahun; selain itu hanya transaksi pada tahun tsb.
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b, int rekap[][JML_BULAN], int tahun = 0);
int  totalBaris(const int rekap[][JML_BULAN], int baris);
int  totalKolom(const int rekap[][JML_BULAN], int kolom);
int  kategoriTerpopuler(const int rekap[][JML_BULAN]);  // -1 jika kosong
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);

// =====================================================================
// ---- Utilitas masukan (util.cpp), dipakai bersama ----
// =====================================================================
// Semua mengembalikan false bila masukan habis (EOF).
bool bacaBaris(const string& prompt, string& hasil);
bool bacaInt(const string& prompt, int& hasil);          // validasi: bilangan bulat
bool bacaIntRentang(const string& prompt, int minimal, int maksimal, int& hasil);
bool bacaTanggal(const string& prompt, Tanggal& tgl);    // format: "hari bulan tahun"

#endif
