#ifndef SEMINAR_H
#define SEMINAR_H

#include <string>
using namespace std;

/*
 * TUGAS BESAR STRUKTUR DATA
 * Topik 7 - Pendaftaran Sesi Seminar (MLL-01)
 *
 * Struktur:
 * - Parent list : Peserta
 * - Child list  : Sesi
 * - Relasi      : list relasi pada setiap node Peserta
 * - BST         : indeks pencarian Peserta berdasarkan NIM/ID
 *
 * Catatan:
 * - Tidak menggunakan break atau return di dalam perulangan.
 * - Tidak menggunakan variabel global.
 * - Waktu menggunakan format HH:MM agar dapat dibandingkan secara leksikografis.
 */

// ---------- Struktur data ----------

struct Sesi {
    string kode;
    string judul;
    string pembicara;
    string ruang;
    int kuota;
    string mulai;
    string selesai;
    Sesi* next;
};

struct Relasi {
    Sesi* tujuan;
    bool sudahCheckIn;
    Relasi* next;
};

struct Peserta {
    string nim;
    string nama;
    string instansi;
    Relasi* firstRelasi;
    Peserta* next;
};

struct NodeBST {
    string keyNIM;
    Peserta* dataPeserta;
    NodeBST* kiri;
    NodeBST* kanan;
};

struct MLL {
    Peserta* firstPeserta;
    Sesi* firstSesi;
};

// ---------- Inisialisasi dan pencarian ----------
void inisialisasiMLL(MLL& L);
Peserta* cariPesertaList(MLL& L, const string& nim);
Sesi* cariSesi(MLL& L, const string& kode);
Peserta* cariPesertaBST(NodeBST* T, const string& nim);
NodeBST* buatNodeBST(Peserta* data);
void insertBST(NodeBST*& T, Peserta* data);

// ---------- Tambah data ----------
bool tambahPeserta(MLL& L, NodeBST*& T,
                   const string& nim, const string& nama,
                   const string& instansi);
bool waktuValid(const string& mulai, const string& selesai);
bool tambahSesi(MLL& L, const string& kode, const string& judul,
                const string& pembicara, const string& ruang,
                int kuota, const string& mulai, const string& selesai);

// ---------- Operasi relasi MLL ----------
int hitungPendaftarSesi(MLL& L, Sesi* target);
bool pesertaSudahIkut(Peserta* p, Sesi* target);
bool jadwalBentrok(Peserta* p, Sesi* sesiBaru);
bool daftarKeSesi(MLL& L, const string& nim, const string& kodeSesi);
bool hapusPendaftaran(MLL& L, const string& nim, const string& kodeSesi);

// ---------- Check-in dan laporan ----------
void tampilSesiPeserta(Peserta* p);
bool checkInPeserta(MLL& L, NodeBST* T,
                    const string& nim, const string& kodeSesi);
void tampilPeserta(MLL& L);
void tampilSesi(MLL& L);
void tampilSesiPopuler(MLL& L);
void tampilSesiBelumKuotaMinimal(MLL& L, int minKuota);

// ---------- Dealokasi memori ----------
void hapusBST(NodeBST*& T);
void hapusSemuaData(MLL& L, NodeBST*& T);

#endif
