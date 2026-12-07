// uji.cpp - pengujian otomatis SiPus (pola fungsi cek())
// Bagian 1: kasus uji modul Mahasiswa A (F1, F5, F6)  -> ditulis Mahasiswa B (uji silang)
// Bagian 2: kasus uji modul Mahasiswa B (F2, F3, F4, F7, F8) -> ditulis untuk uji silang
//           dan diperiksa oleh Mahasiswa A.
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

// Menangkap keluaran cout dari sebuah fungsi (untuk fungsi yang mencetak hasil).
template <class F>
string tangkap(F aksi) {
    ostringstream os;
    streambuf* lama = cout.rdbuf(os.rdbuf());
    aksi();
    cout.rdbuf(lama);
    return os.str();
}

bool memuat(const string& teks, const string& cari) {
    return teks.find(cari) != string::npos;
}

// ---------- Data contoh bersama ----------
// Kapasitas awal sengaja 2 agar pembesaran array teruji.
void siapkan(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    inisialisasi(b, 2);
    inisialisasi(a, 2);
    inisialisasi(t, 2);
    tambahBuku(b, Buku{"BK-001", "Algoritma",     "Budi", 0, 2023, 2, 0});
    tambahBuku(b, Buku{"BK-002", "Struktur Data", "Wati", 0, 2024, 1, 0});
    tambahBuku(b, Buku{"BK-003", "Basis Data",    "Sari", 1, 2022, 5, 0});
    tambahBuku(b, Buku{"BK-004", "Jaringan",      "Andi", 2, 2021, 5, 0});
    tambahAnggota(a, Anggota{"AG-001", "Ayu",  "Informatika", 0});
    tambahAnggota(a, Anggota{"AG-002", "Bagus", "Informatika", 0});
    tambahAnggota(a, Anggota{"AG-003", "Citra", "Sistem Informasi", 0});
}

// =====================================================================
// BAGIAN 1 - Modul A (F1, F5, F6)
// =====================================================================
void ujiModulA() {
    cout << "\n--- Bagian 1: modul buku (F1, F5, F6) ---\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    cek(d.n == 0 && d.kapasitas == 2 && d.data != nullptr, "A: inisialisasi kapasitas 2");

    tambahBuku(d, Buku{"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, Buku{"BK-001", "Algoritma",     "Budi", 0, 2023, 1, 0});
    tambahBuku(d, Buku{"BK-003", "Basis Data",    "Sari", 1, 2022, 2, 0});  // memicu pembesaran
    cek(d.n == 3 && d.kapasitas >= 3, "A: array membesar saat penuh");
    cek(d.data[0].kode == "BK-002" && d.data[2].judul == "Basis Data",
        "A: isi lama tetap utuh setelah pembesaran");

    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda) && d.n == 3, "A: kode ganda ditolak");
    cek(!tambahBuku(d, Buku{"XX-9", "Salah Format", "Z", 0, 2020, 1, 0}),
        "A: format kode salah ditolak");

    Buku* p = cariKode(d, "BK-003");
    cek(p != nullptr && p->judul == "Basis Data", "A: cariKode menemukan buku");
    if (p != nullptr) { p->stok = 9; }
    cek(cariKode(d, "BK-003")->stok == 9, "A: cariKode mengembalikan pointer ke data asli");
    cek(cariKode(d, "BK-999") == nullptr, "A: cariKode kode tidak ada -> nullptr");

    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002" && d.data[2].kode == "BK-003",
        "A: urutkanKode menaik");
    cek(d.data[0].judul == "Algoritma" && d.data[0].penulis == "Budi" && d.data[0].stok == 1,
        "A: pengurutan menukar record utuh (judul/penulis/stok ikut pindah)");

    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == 2, "A: binary search rekursif (ketemu, indeks 2)");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-001") == 0, "A: binary search elemen pertama");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-009") == -1, "A: binary search tidak ada -> -1");
    cek(binarySearchKode(d.data, 0, -1, "BK-001") == -1, "A: binary search rentang kosong -> -1");

    string keluar = tangkap([&]() { cariJudul(d, "ALGO"); });
    cek(memuat(keluar, "Algoritma") && !memuat(keluar, "Basis Data"),
        "A: cariJudul tidak peka huruf besar/kecil");
    keluar = tangkap([&]() { cariJudul(d, "data"); });
    cek(memuat(keluar, "Struktur Data") && memuat(keluar, "Basis Data"),
        "A: cariJudul potongan judul menemukan lebih dari satu buku");
    keluar = tangkap([&]() { cariJudul(d, "zzzz"); });
    cek(!memuat(keluar, "BK-"), "A: cariJudul tanpa hasil tidak mencetak buku");

    cek(hapusBuku(d, "BK-002") && d.n == 2 && cariKode(d, "BK-002") == nullptr,
        "A: hapusBuku menghapus dan jumlah berkurang");
    cek(!hapusBuku(d, "BK-777"), "A: hapusBuku kode tidak ada -> false");

    // ---- validasi tambahan F1 ----
    cek(kodeBukuValid("BK-001") && !kodeBukuValid("BK-01") && !kodeBukuValid("bk-001") &&
        !kodeBukuValid("BK-0A1") && !kodeBukuValid(""), "A: validasi format kode BK-xxx");
    cek(!tambahBuku(d, Buku{"BK-050", "", "Z", 0, 2020, 1, 0}), "A: judul kosong ditolak");
    cek(!tambahBuku(d, Buku{"BK-050", "J", "Z", 9, 2020, 1, 0}), "A: kategori di luar rentang ditolak");
    cek(!tambahBuku(d, Buku{"BK-050", "J", "Z", 0, 1200, 1, 0}), "A: tahun tidak masuk akal ditolak");
    cek(!tambahBuku(d, Buku{"BK-050", "J", "Z", 0, 2020, -1, 0}), "A: stok negatif ditolak");

    cek(ubahBuku(d, "BK-001", "Algoritma Lanjut", "Budi S.", 2, 2025) &&
        cariKode(d, "BK-001")->judul == "Algoritma Lanjut" && cariKode(d, "BK-001")->kategori == 2,
        "A: ubahBuku mengubah judul, penulis, kategori, tahun");
    cek(cariKode(d, "BK-001")->stok == 1 && cariKode(d, "BK-001")->kode == "BK-001",
        "A: ubahBuku tidak mengubah kode dan stok");
    cek(!ubahBuku(d, "BK-404", "J", "P", 0, 2020), "A: ubahBuku kode tidak ada -> false");
    cek(!ubahBuku(d, "BK-001", "J", "P", 7, 2020) && cariKode(d, "BK-001")->judul == "Algoritma Lanjut",
        "A: ubahBuku data tidak valid ditolak tanpa mengubah apa pun");
    cek(tambahStok(d, "BK-001", 4) && cariKode(d, "BK-001")->stok == 5, "A: tambahStok");
    cek(!tambahStok(d, "BK-001", 0) && !tambahStok(d, "BK-404", 2), "A: tambahStok jumlah 0 / kode tidak ada ditolak");
    keluar = tangkap([&]() { tampilBuku(d); });
    cek(memuat(keluar, "BK-001") && memuat(keluar, "Basis Data") && memuat(keluar, "Jaringan"),
        "A: tampilBuku mencetak tabel beserta nama kategori");

    // ---- F6: pengurutan judul dan jumlah dipinjam ----
    DaftarBuku e;
    inisialisasi(e, 2);
    tambahBuku(e, Buku{"BK-002", "struktur data", "Wati", 0, 2024, 3, 4});
    tambahBuku(e, Buku{"BK-001", "Algoritma",     "Budi", 0, 2023, 1, 9});
    tambahBuku(e, Buku{"BK-003", "basis data",    "Sari", 1, 2022, 2, 4});
    tambahBuku(e, Buku{"BK-004", "Jaringan",      "Andi", 2, 2021, 5, 0});
    tambahBuku(e, Buku{"BK-005", "Kalkulus",      "Dewi", 3, 2020, 2, 7});
    urutkanJudul(e);
    cek(e.data[0].judul == "Algoritma" && e.data[1].judul == "basis data" && e.data[2].judul == "Jaringan" &&
        e.data[3].judul == "Kalkulus" && e.data[4].judul == "struktur data",
        "A: urutkanJudul tidak peka huruf besar/kecil");
    cek(e.data[1].kode == "BK-003" && e.data[1].penulis == "Sari" && e.data[1].totalDipinjam == 4,
        "A: urutkanJudul menukar record utuh");

    DaftarBuku f;
    inisialisasi(f, 5);
    for (int i = 0; i < e.n; i++) f.data[i] = e.data[i];
    f.n = e.n;
    int bandingMerge = urutkanDipinjam(e);
    // Harapan: 9 (BK-001), 7 (BK-005), 4 (BK-002), 4 (BK-003) [seri -> kode kecil dulu], 0 (BK-004)
    cek(e.data[0].kode == "BK-001" && e.data[1].kode == "BK-005" && e.data[2].kode == "BK-002" &&
        e.data[3].kode == "BK-003" && e.data[4].kode == "BK-004", "A: urutkanDipinjam menurun, seri -> kode terkecil dulu");
    int bandingSederhana = urutkanDipinjamSederhana(f);
    bool sama = true;
    for (int i = 0; i < e.n; i++) if (e.data[i].kode != f.data[i].kode) sama = false;
    cek(sama && bandingMerge > 0 && bandingSederhana > 0, "A: merge sort dan insertion sort menghasilkan urutan sama");
    DaftarBuku kosong;
    inisialisasi(kosong, 1);
    urutkanJudul(kosong);
    cek(urutkanDipinjam(kosong) == 0 && urutkanDipinjamSederhana(kosong) == 0, "A (batas): urut array kosong aman");
    urutkanKode(kosong);
    cek(kosong.n == 0, "A (batas): urutkanKode array kosong aman");
    tambahBuku(kosong, Buku{"BK-001", "Satu", "P", 0, 2020, 1, 0});
    cek(urutkanDipinjam(kosong) == 0 && kosong.data[0].kode == "BK-001", "A (batas): urut satu elemen aman");
    bebaskan(kosong); bebaskan(e); bebaskan(f);

    bebaskan(d);
    cek(d.data == nullptr && d.n == 0, "A: bebaskan -> data nullptr");
}

// =====================================================================
// BAGIAN 2 - Modul B (F2, F3, F4, F7, F8)
// =====================================================================
void ujiAnggota() {
    cout << "\n--- Bagian 2a: anggota (F2) ---\n";
    DaftarAnggota a;
    inisialisasi(a, 2);
    cek(a.n == 0 && a.kapasitas == 2, "B: inisialisasi DaftarAnggota");

    cek(idAnggotaValid("AG-001") && !idAnggotaValid("AG-1") && !idAnggotaValid("ag-001") &&
        !idAnggotaValid("AG-0A1") && !idAnggotaValid(""), "B: validasi format ID AG-xxx");

    cek(tambahAnggota(a, Anggota{"AG-001", "Ayu", "Informatika", 2}), "B: tambah anggota");
    cek(a.data[0].sedangPinjam == 0, "B: anggota baru dipaksa sedangPinjam = 0");
    tambahAnggota(a, Anggota{"AG-002", "Bagus", "Informatika", 0});
    tambahAnggota(a, Anggota{"AG-003", "Citra", "Sistem Informasi", 0});  // memicu pembesaran
    cek(a.n == 3 && a.kapasitas >= 3, "B: array anggota membesar");
    cek(a.data[0].nama == "Ayu" && a.data[2].id == "AG-003", "B: isi anggota utuh setelah pembesaran");
    cek(!tambahAnggota(a, Anggota{"AG-002", "Palsu", "X", 0}) && a.n == 3, "B: ID anggota ganda ditolak");
    cek(!tambahAnggota(a, Anggota{"A-9", "Salah", "X", 0}), "B: format ID salah ditolak");
    cek(!tambahAnggota(a, Anggota{"AG-009", "", "X", 0}), "B: nama kosong ditolak");

    cek(ubahAnggota(a, "AG-001", "Ayu Lestari", "Sistem Informasi") &&
        cariAnggota(a, "AG-001")->nama == "Ayu Lestari", "B: ubah anggota");
    cek(!ubahAnggota(a, "AG-404", "A", "B"), "B: ubah anggota tidak ada -> false");
    cek(cariAnggota(a, "AG-404") == nullptr, "B: cariAnggota tidak ada -> nullptr");

    string keluar = tangkap([&]() { tampilAnggota(a); });
    cek(memuat(keluar, "Ayu Lestari") && memuat(keluar, "AG-003"), "B: tampilAnggota mencetak semua anggota");

    bebaskan(a);
    cek(a.data == nullptr && a.n == 0 && a.kapasitas == 0, "B: bebaskan DaftarAnggota");
}

void ujiTanggal() {
    cout << "\n--- Bagian 2b: tanggal dan denda ---\n";
    cek(tanggalValid(Tanggal{29, 2, 2028}), "B: 29 Feb 2028 (kabisat) valid");
    cek(!tanggalValid(Tanggal{29, 2, 2027}), "B: 29 Feb 2027 tidak valid");
    cek(!tanggalValid(Tanggal{31, 4, 2026}) && !tanggalValid(Tanggal{0, 1, 2026}) &&
        !tanggalValid(Tanggal{1, 13, 2026}), "B: hari/bulan di luar rentang tidak valid");
    cek(selisihHari(Tanggal{3, 11, 2026}, Tanggal{10, 11, 2026}) == 7, "B: selisih 7 hari dalam satu bulan");
    cek(selisihHari(Tanggal{28, 2, 2028}, Tanggal{1, 3, 2028}) == 2, "B: selisih melewati Feb kabisat = 2");
    cek(selisihHari(Tanggal{28, 2, 2027}, Tanggal{1, 3, 2027}) == 1, "B: selisih melewati Feb biasa = 1");
    cek(selisihHari(Tanggal{25, 12, 2026}, Tanggal{5, 1, 2027}) == 11, "B: selisih melewati pergantian tahun");
    cek(selisihHari(Tanggal{10, 11, 2026}, Tanggal{3, 11, 2026}) == -7, "B: selisih negatif bila terbalik");
    Tanggal t = tambahHari(Tanggal{3, 11, 2026}, 7);
    cek(t.hari == 10 && t.bulan == 11 && t.tahun == 2026, "B: tambahHari 3/11/2026 + 7 = 10/11/2026");
    t = tambahHari(Tanggal{28, 12, 2026}, 7);
    cek(t.hari == 4 && t.bulan == 1 && t.tahun == 2027, "B: tambahHari melewati tahun baru");
    cek(formatTanggal(Tanggal{3, 1, 2026}) == "03/01/2026", "B: formatTanggal dd/mm/yyyy");
    cek(formatRupiah(0) == "Rp0" && formatRupiah(1000) == "Rp1.000" && formatRupiah(1234567) == "Rp1.234.567",
        "B: formatRupiah dengan pemisah ribuan");

    int telat = -1, denda = -1;
    hitungDenda(Tanggal{3, 11, 2026}, Tanggal{10, 11, 2026}, telat, denda);
    cek(telat == 0 && denda == 0, "B: hitungDenda tepat 7 hari -> tanpa denda");
    hitungDenda(Tanggal{3, 11, 2026}, Tanggal{11, 11, 2026}, telat, denda);
    cek(telat == 1 && denda == 1000, "B: hitungDenda terlambat 1 hari = Rp1.000");
    hitungDenda(Tanggal{3, 11, 2026}, Tanggal{20, 11, 2026}, telat, denda);
    cek(telat == 10 && denda == 10000, "B: hitungDenda terlambat 10 hari = Rp10.000");
    hitungDenda(Tanggal{3, 11, 2026}, Tanggal{5, 11, 2026}, telat, denda);
    cek(telat == 0 && denda == 0, "B: hitungDenda lebih cepat dari batas -> tanpa denda");
}

void ujiPinjam() {
    cout << "\n--- Bagian 2c: peminjaman (F3) ---\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    siapkan(b, a, t);
    string pesan;
    Tanggal tgl = {3, 11, 2026};

    cek(pinjamBuku(t, b, a, "AG-001", "BK-001", tgl, &pesan) && t.n == 1, "B: pinjam buku berhasil");
    cek(memuat(pesan, "Nomor transaksi: 1") && memuat(pesan, "10/11/2026"), "B: pesan memuat nomor dan batas kembali");
    cek(cariKode(b, "BK-001")->stok == 1 && cariKode(b, "BK-001")->totalDipinjam == 1 &&
        cariAnggota(a, "AG-001")->sedangPinjam == 1, "B: stok, totalDipinjam, sedangPinjam terbarui sekaligus");
    cek(t.data[0].idAnggota == "AG-001" && t.data[0].kodeBuku == "BK-001" && !t.data[0].selesai &&
        t.data[0].denda == 0, "B: isi record transaksi benar");

    pinjamBuku(t, b, a, "AG-001", "BK-003", tgl);
    pinjamBuku(t, b, a, "AG-001", "BK-004", tgl);   // buku ke-3, transaksi ke-3 -> array membesar
    cek(t.n == 3 && t.kapasitas >= 3 && cariAnggota(a, "AG-001")->sedangPinjam == 3,
        "B: anggota boleh pinjam 3 buku; array transaksi membesar");
    cek(t.data[0].kodeBuku == "BK-001" && t.data[2].nomor == 3, "B: transaksi lama utuh setelah pembesaran");

    cek(!pinjamBuku(t, b, a, "AG-001", "BK-002", tgl, &pesan) && memuat(pesan, "batas") && t.n == 3,
        "B (batas): buku ke-4 ditolak");
    cek(cariKode(b, "BK-002")->stok == 1, "B: penolakan tidak mengubah stok");

    cek(pinjamBuku(t, b, a, "AG-002", "BK-002", tgl), "B: anggota lain meminjam stok terakhir");
    cek(!pinjamBuku(t, b, a, "AG-003", "BK-002", tgl, &pesan) && memuat(pesan, "stok"),
        "B (batas): stok 0 ditolak");
    cek(cariAnggota(a, "AG-003")->sedangPinjam == 0, "B: penolakan tidak mengubah sedangPinjam");
    cek(!pinjamBuku(t, b, a, "AG-404", "BK-001", tgl, &pesan) && memuat(pesan, "Anggota"),
        "B: anggota tidak ada ditolak");
    cek(!pinjamBuku(t, b, a, "AG-003", "BK-404", tgl, &pesan) && memuat(pesan, "Buku"),
        "B: buku tidak ada ditolak");
    cek(!pinjamBuku(t, b, a, "AG-003", "BK-003", Tanggal{31, 2, 2026}, &pesan) && memuat(pesan, "Tanggal"),
        "B: tanggal tidak valid ditolak");

    bebaskan(b); bebaskan(a); bebaskan(t);
    cek(t.data == nullptr && a.data == nullptr && b.data == nullptr, "B: semua daftar dibebaskan");
}

void ujiKembali() {
    cout << "\n--- Bagian 2d: pengembalian dan denda (F4) ---\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    siapkan(b, a, t);
    string pesan;
    pinjamBuku(t, b, a, "AG-001", "BK-001", Tanggal{3, 11, 2026});   // #1
    pinjamBuku(t, b, a, "AG-001", "BK-003", Tanggal{3, 11, 2026});   // #2
    pinjamBuku(t, b, a, "AG-002", "BK-004", Tanggal{1, 11, 2026});   // #3

    cek(kembalikanBuku(t, b, a, 1, Tanggal{10, 11, 2026}, &pesan) && memuat(pesan, "tepat waktu"),
        "B (batas): kembali tepat waktu (hari ke-7)");
    cek(t.data[0].selesai && t.data[0].denda == 0 && t.data[0].tglKembali.hari == 10,
        "B: record selesai, denda 0, tglKembali terisi");
    cek(cariKode(b, "BK-001")->stok == 2 && cariAnggota(a, "AG-001")->sedangPinjam == 1,
        "B: stok kembali bertambah, sedangPinjam berkurang");

    cek(kembalikanBuku(t, b, a, 2, Tanggal{15, 11, 2026}, &pesan) && memuat(pesan, "5 hari") && memuat(pesan, "Rp5.000"),
        "B (batas): terlambat 5 hari -> denda Rp5.000");
    cek(t.data[1].denda == 5000, "B: denda tersimpan di record transaksi");

    cek(!kembalikanBuku(t, b, a, 1, Tanggal{12, 11, 2026}, &pesan) && memuat(pesan, "sudah selesai"),
        "B: pengembalian ganda ditolak");
    cek(cariKode(b, "BK-001")->stok == 2, "B: pengembalian ganda tidak menambah stok lagi");
    cek(!kembalikanBuku(t, b, a, 99, Tanggal{12, 11, 2026}, &pesan) && memuat(pesan, "tidak ditemukan"),
        "B: nomor transaksi tidak ada ditolak");
    cek(!kembalikanBuku(t, b, a, 3, Tanggal{30, 10, 2026}, &pesan) && memuat(pesan, "lebih awal"),
        "B: tanggal kembali sebelum tanggal pinjam ditolak");
    cek(!t.data[2].selesai && cariKode(b, "BK-004")->stok == 4, "B: penolakan tidak mengubah data");
    cek(!kembalikanBuku(t, b, a, 3, Tanggal{40, 1, 2026}, &pesan), "B: tanggal kembali tidak valid ditolak");
    cek(bukuMasihDipinjam(t, "BK-004") && !bukuMasihDipinjam(t, "BK-001") && !bukuMasihDipinjam(t, "BK-999"),
        "B: bukuMasihDipinjam (dasar aturan: buku dipinjam tidak boleh dihapus)");
    kembalikanBuku(t, b, a, 3, Tanggal{9, 11, 2026});
    cek(!bukuMasihDipinjam(t, "BK-004"), "B: bukuMasihDipinjam false setelah dikembalikan");

    bebaskan(b); bebaskan(a); bebaskan(t);
}

void ujiRekursifDanLaporan() {
    cout << "\n--- Bagian 2e: rekursif (F8) dan laporan (F7) ---\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    siapkan(b, a, t);
    cek(totalDendaRekursif(t.data, t.n) == 0, "B: totalDendaRekursif array kosong = 0");

    // Buku: BK-001 (kat 0), BK-002 (kat 0), BK-003 (kat 1), BK-004 (kat 2)
    pinjamBuku(t, b, a, "AG-001", "BK-001", Tanggal{3, 1, 2026});   // #1 Jan, kat 0
    pinjamBuku(t, b, a, "AG-001", "BK-003", Tanggal{5, 1, 2026});   // #2 Jan, kat 1
    pinjamBuku(t, b, a, "AG-002", "BK-004", Tanggal{2, 3, 2026});   // #3 Mar, kat 2
    kembalikanBuku(t, b, a, 1, Tanggal{20, 1, 2026});   // 17 hari -> telat 10 -> 10.000
    kembalikanBuku(t, b, a, 2, Tanggal{9, 1, 2026});    // 4 hari -> 0
    kembalikanBuku(t, b, a, 3, Tanggal{12, 3, 2026});   // 10 hari -> telat 3 -> 3.000
    pinjamBuku(t, b, a, "AG-001", "BK-002", Tanggal{7, 3, 2026});   // #4 Mar, kat 0, belum kembali
    pinjamBuku(t, b, a, "AG-002", "BK-001", Tanggal{1, 1, 2027});   // #5 Jan 2027, kat 0

    cek(totalDendaRekursif(t.data, t.n) == 13000, "B: totalDendaRekursif = 10.000 + 0 + 3.000 + 0 + 0");
    cek(totalDendaRekursif(t.data, 1) == 10000 && totalDendaRekursif(t.data, 0) == 0,
        "B: totalDendaRekursif untuk n kecil (n=1 dan n=0)");

    string keluar;
    int jumlah = 0;
    keluar = tangkap([&]() { jumlah = riwayatRekursif(t.data, t.n, "AG-001"); });
    cek(jumlah == 3, "B: riwayatRekursif menghitung 3 transaksi AG-001");
    cek(keluar.find("BK-001") < keluar.find("BK-003") && keluar.find("BK-003") < keluar.find("BK-002"),
        "B: riwayat tercetak dari transaksi tertua ke terbaru");
    cek(memuat(keluar, "(belum kembali)") && memuat(keluar, "Rp10.000"), "B: riwayat memuat status dan denda");
    keluar = tangkap([&]() { jumlah = riwayatRekursif(t.data, t.n, "AG-003"); });
    cek(jumlah == 0 && keluar.empty(), "B: riwayat anggota tanpa transaksi = 0");

    // ---- F7: rekap semua tahun ----
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap);
    cek(rekap[0][0] == 2 && rekap[1][0] == 1 && rekap[2][2] == 1 && rekap[0][2] == 1,
        "B: isiRekap menghitung kategori x bulan (semua tahun)");
    cek(totalBaris(rekap, 0) == 3 && totalBaris(rekap, 1) == 1 && totalBaris(rekap, 3) == 0,
        "B: totalBaris benar");
    cek(totalKolom(rekap, 0) == 3 && totalKolom(rekap, 2) == 2 && totalKolom(rekap, 5) == 0,
        "B: totalKolom benar");
    int totalSemua = 0;
    for (int i = 0; i < JML_KATEGORI; i++) totalSemua += totalBaris(rekap, i);
    cek(totalSemua == t.n, "B: jumlah seluruh sel = jumlah transaksi");
    cek(kategoriTerpopuler(rekap) == 0, "B: kategori terpopuler = Pemrograman");

    isiRekap(t, b, rekap, 2026);
    cek(totalBaris(rekap, 0) == 2 && totalKolom(rekap, 0) == 2, "B: isiRekap filter tahun 2026 (mengabaikan 2027)");
    cek(kategoriTerpopuler(rekap) == 0, "B: terpopuler tahun 2026 tetap kategori 0");

    // Seri: satu peminjaman kategori 1 dan satu kategori 2 -> indeks terkecil menang
    int seri[JML_KATEGORI][JML_BULAN] = {};
    seri[1][0] = 1;
    seri[2][4] = 1;
    cek(kategoriTerpopuler(seri) == 1, "B (batas): seri -> kategori berindeks terkecil");
    int kosong[JML_KATEGORI][JML_BULAN] = {};
    cek(kategoriTerpopuler(kosong) == -1, "B (batas): tanpa peminjaman -> -1");

    keluar = tangkap([&]() { tampilRekap(rekap, NAMA_KATEGORI); });
    cek(memuat(keluar, "Pemrograman") && memuat(keluar, "Total") && memuat(keluar, "Kategori terpopuler: Pemrograman"),
        "B: tampilRekap memuat total dan kategori terpopuler");
    keluar = tangkap([&]() { tampilRekap(kosong, NAMA_KATEGORI); });
    cek(memuat(keluar, "Belum ada peminjaman"), "B: tampilRekap kosong tidak crash");

    // Kategori buku yang sudah dihapus tidak boleh membuat program crash/salah hitung
    hapusBuku(b, "BK-004");
    isiRekap(t, b, rekap);
    cek(totalKolom(rekap, 2) == 1, "B (batas): transaksi buku yang sudah dihapus dilewati dengan aman");

    bebaskan(b); bebaskan(a); bebaskan(t);
}

int main() {
    ujiModulA();
    ujiAnggota();
    ujiTanggal();
    ujiPinjam();
    ujiKembali();
    ujiRekursifDanLaporan();
    cout << "\n==== " << lulus << " lulus, " << gagal << " gagal (total "
         << lulus + gagal << " kasus uji) ====\n";
    return gagal == 0 ? 0 : 1;
}
