#ifndef SEMINAR_H
#define SEMINAR_H

#include <string>
using namespace std;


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

void inisialisasiMLL(MLL& L);
Peserta* cariPesertaList(MLL& L, const string& nim);
Sesi* cariSesi(MLL& L, const string& kode);
Peserta* cariPesertaBST(NodeBST* T, const string& nim);
NodeBST* buatNodeBST(Peserta* data);
void insertBST(NodeBST*& T, Peserta* data);

bool tambahPeserta(MLL& L, NodeBST*& T,
                   const string& nim, const string& nama,
                   const string& instansi);
bool waktuValid(const string& mulai, const string& selesai);
bool tambahSesi(MLL& L, const string& kode, const string& judul,
                const string& pembicara, const string& ruang,
                int kuota, const string& mulai, const string& selesai);

int hitungPendaftarSesi(MLL& L, Sesi* target);
bool pesertaSudahIkut(Peserta* p, Sesi* target);
bool jadwalBentrok(Peserta* p, Sesi* sesiBaru);
bool daftarKeSesi(MLL& L, const string& nim, const string& kodeSesi);
bool hapusPendaftaran(MLL& L, const string& nim, const string& kodeSesi);

void tampilSesiPeserta(Peserta* p);
bool checkInPeserta(MLL& L, NodeBST* T,
                    const string& nim, const string& kodeSesi);
void tampilPeserta(MLL& L);
void tampilSesi(MLL& L);
void tampilSesiPopuler(MLL& L);
void tampilSesiBelumKuotaMinimal(MLL& L, int minKuota);

void hapusBST(NodeBST*& T);
void hapusSemuaData(MLL& L, NodeBST*& T);

#endif
