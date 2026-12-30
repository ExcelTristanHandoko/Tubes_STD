#include <iostream>
#include "seminar.h"
using namespace std;

// ---------- Inisialisasi dan pencarian ----------

void inisialisasiMLL(MLL& L) {
    L.firstPeserta = nullptr;
    L.firstSesi = nullptr;
}

Peserta* cariPesertaList(MLL& L, const string& nim) {
    Peserta* p = L.firstPeserta;
    while (p != nullptr && p->nim != nim) {
        p = p->next;
    }
    return p;
}

Sesi* cariSesi(MLL& L, const string& kode) {
    Sesi* s = L.firstSesi;
    while (s != nullptr && s->kode != kode) {
        s = s->next;
    }
    return s;
}

Peserta* cariPesertaBST(NodeBST* T, const string& nim) {
    NodeBST* p = T;
    while (p != nullptr && p->keyNIM != nim) {
        if (nim < p->keyNIM) {
            p = p->kiri;
        } else {
            p = p->kanan;
        }
    }
    if (p == nullptr) {
        return nullptr;
    }
    return p->dataPeserta;
}

NodeBST* buatNodeBST(Peserta* data) {
    NodeBST* baru = new NodeBST;
    baru->keyNIM = data->nim;
    baru->dataPeserta = data;
    baru->kiri = nullptr;
    baru->kanan = nullptr;
    return baru;
}

void insertBST(NodeBST*& T, Peserta* data) {
    if (T == nullptr) {
        T = buatNodeBST(data);
    } else if (data->nim < T->keyNIM) {
        insertBST(T->kiri, data);
    } else if (data->nim > T->keyNIM) {
        insertBST(T->kanan, data);
    }
}

// ---------- Tambah data ----------

bool tambahPeserta(MLL& L, NodeBST*& T,
                   const string& nim, const string& nama,
                   const string& instansi) {
    bool berhasil = false;
    if (nim != "" && cariPesertaList(L, nim) == nullptr) {
        Peserta* baru = new Peserta;
        baru->nim = nim;
        baru->nama = nama;
        baru->instansi = instansi;
        baru->firstRelasi = nullptr;
        baru->next = L.firstPeserta;
        L.firstPeserta = baru;

        insertBST(T, baru);
        berhasil = true;
    }
    return berhasil;
}

bool waktuValid(const string& mulai, const string& selesai) {
    bool valid = false;
    if (mulai.length() == 5 && selesai.length() == 5 &&
        mulai[2] == ':' && selesai[2] == ':' &&
        mulai >= "00:00" && mulai <= "23:59" &&
        selesai >= "00:00" && selesai <= "23:59" &&
        mulai < selesai) {
        valid = true;
    }
    return valid;
}

bool tambahSesi(MLL& L, const string& kode, const string& judul,
                const string& pembicara, const string& ruang,
                int kuota, const string& mulai, const string& selesai) {
    bool berhasil = false;
    if (kode != "" && cariSesi(L, kode) == nullptr &&
        kuota > 0 && waktuValid(mulai, selesai)) {
        Sesi* baru = new Sesi;
        baru->kode = kode;
        baru->judul = judul;
        baru->pembicara = pembicara;
        baru->ruang = ruang;
        baru->kuota = kuota;
        baru->mulai = mulai;
        baru->selesai = selesai;
        baru->next = L.firstSesi;
        L.firstSesi = baru;
        berhasil = true;
    }
    return berhasil;
}

// ---------- Operasi relasi MLL ----------

int hitungPendaftarSesi(MLL& L, Sesi* target) {
    int jumlah = 0;
    Peserta* p = L.firstPeserta;
    while (p != nullptr) {
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            if (r->tujuan == target) {
                jumlah++;
            }
            r = r->next;
        }
        p = p->next;
    }
    return jumlah;
}

bool pesertaSudahIkut(Peserta* p, Sesi* target) {
    bool ditemukan = false;
    Relasi* r = p->firstRelasi;
    while (r != nullptr && !ditemukan) {
        if (r->tujuan == target) {
            ditemukan = true;
        } else {
            r = r->next;
        }
    }
    return ditemukan;
}

bool jadwalBentrok(Peserta* p, Sesi* sesiBaru) {
    bool bentrok = false;
    Relasi* r = p->firstRelasi;
    while (r != nullptr && !bentrok) {
        Sesi* lama = r->tujuan;
        if (sesiBaru->mulai < lama->selesai &&
            sesiBaru->selesai > lama->mulai) {
            bentrok = true;
        } else {
            r = r->next;
        }
    }
    return bentrok;
}

bool daftarKeSesi(MLL& L, const string& nim, const string& kodeSesi) {
    bool berhasil = false;
    Peserta* p = cariPesertaList(L, nim);
    Sesi* s = cariSesi(L, kodeSesi);

    if (p != nullptr && s != nullptr) {
        int jumlah = hitungPendaftarSesi(L, s);
        bool penuh = jumlah >= s->kuota;
        bool duplikat = pesertaSudahIkut(p, s);
        bool bentrok = jadwalBentrok(p, s);

        if (!penuh && !duplikat && !bentrok) {
            Relasi* baru = new Relasi;
            baru->tujuan = s;
            baru->sudahCheckIn = false;
            baru->next = p->firstRelasi;
            p->firstRelasi = baru;
            berhasil = true;
        }
    }
    return berhasil;
}

bool hapusPendaftaran(MLL& L, const string& nim, const string& kodeSesi) {
    bool berhasil = false;
    Peserta* p = cariPesertaList(L, nim);
    Sesi* s = cariSesi(L, kodeSesi);

    if (p != nullptr && s != nullptr) {
        Relasi* sekarang = p->firstRelasi;
        Relasi* sebelumnya = nullptr;

        while (sekarang != nullptr && sekarang->tujuan != s) {
            sebelumnya = sekarang;
            sekarang = sekarang->next;
        }

        if (sekarang != nullptr) {
            if (sebelumnya == nullptr) {
                p->firstRelasi = sekarang->next;
            } else {
                sebelumnya->next = sekarang->next;
            }
            delete sekarang;
            berhasil = true;
        }
    }
    return berhasil;
}

// ---------- Check-in dan laporan ----------

void tampilSesiPeserta(Peserta* p) {
    cout << "\nSesi yang diikuti " << p->nama << " (" << p->nim << "):\n";
    Relasi* r = p->firstRelasi;
    if (r == nullptr) {
        cout << "  Belum mendaftar sesi.\n";
    }
    while (r != nullptr) {
        cout << "  - " << r->tujuan->kode << " | "
             << r->tujuan->judul << " | "
             << r->tujuan->mulai << "-" << r->tujuan->selesai
             << " | Check-in: "
             << (r->sudahCheckIn ? "Sudah" : "Belum") << "\n";
        r = r->next;
    }
}

bool checkInPeserta(MLL& L, NodeBST* T,
                    const string& nim, const string& kodeSesi) {
    bool berhasil = false;
    Peserta* p = cariPesertaBST(T, nim);
    if (p != nullptr) {
        tampilSesiPeserta(p);
        Sesi* s = cariSesi(L, kodeSesi);
        if (s != nullptr) {
            Relasi* r = p->firstRelasi;
            while (r != nullptr && r->tujuan != s) {
                r = r->next;
            }
            if (r != nullptr && !r->sudahCheckIn) {
                r->sudahCheckIn = true;
                berhasil = true;
            }
        }
    }
    return berhasil;
}

void tampilPeserta(MLL& L) {
    cout << "\n=== DAFTAR PESERTA ===\n";
    Peserta* p = L.firstPeserta;
    if (p == nullptr) {
        cout << "Belum ada peserta.\n";
    }
    while (p != nullptr) {
        cout << p->nim << " | " << p->nama
             << " | " << p->instansi << "\n";
        p = p->next;
    }
}

void tampilSesi(MLL& L) {
    cout << "\n=== DAFTAR SESI ===\n";
    Sesi* s = L.firstSesi;
    if (s == nullptr) {
        cout << "Belum ada sesi.\n";
    }
    while (s != nullptr) {
        cout << s->kode << " | " << s->judul
             << " | " << s->pembicara
             << " | " << s->ruang
             << " | Kuota " << s->kuota
             << " | " << s->mulai << "-" << s->selesai
             << " | Pendaftar " << hitungPendaftarSesi(L, s)
             << "\n";
        s = s->next;
    }
}

void tampilSesiPopuler(MLL& L) {
    Sesi* s = L.firstSesi;
    int maksimum = -1;
    while (s != nullptr) {
        int jumlah = hitungPendaftarSesi(L, s);
        if (jumlah > maksimum) {
            maksimum = jumlah;
        }
        s = s->next;
    }

    cout << "\n=== SESI TERPOPULER ===\n";
    if (maksimum <= 0) {
        cout << "Belum ada pendaftaran sesi.\n";
    } else {
        s = L.firstSesi;
        while (s != nullptr) {
            int jumlah = hitungPendaftarSesi(L, s);
            if (jumlah == maksimum) {
                cout << s->kode << " | " << s->judul
                     << " | " << jumlah << " pendaftar\n";
            }
            s = s->next;
        }
    }
}

void tampilSesiBelumKuotaMinimal(MLL& L, int minKuota) {
    cout << "\n=== SESI DI BAWAH KUOTA MINIMAL (" << minKuota << ") ===\n";
    Sesi* s = L.firstSesi;
    bool ada = false;
    while (s != nullptr) {
        int jumlah = hitungPendaftarSesi(L, s);
        if (jumlah < minKuota) {
            cout << s->kode << " | " << s->judul
                 << " | " << jumlah << " pendaftar\n";
            ada = true;
        }
        s = s->next;
    }
    if (!ada) {
        cout << "Tidak ada sesi yang berada di bawah ambang minimal.\n";
    }
}

// ---------- Dealokasi memori ----------

void hapusBST(NodeBST*& T) {
    if (T != nullptr) {
        hapusBST(T->kiri);
        hapusBST(T->kanan);
        delete T;
        T = nullptr;
    }
}

void hapusSemuaData(MLL& L, NodeBST*& T) {
    Peserta* p = L.firstPeserta;
    while (p != nullptr) {
        Peserta* pNext = p->next;
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            Relasi* rNext = r->next;
            delete r;
            r = rNext;
        }
        delete p;
        p = pNext;
    }
    L.firstPeserta = nullptr;

    Sesi* s = L.firstSesi;
    while (s != nullptr) {
        Sesi* sNext = s->next;
        delete s;
        s = sNext;
    }
    L.firstSesi = nullptr;

    // Node BST dihapus terpisah; node Peserta sudah dihapus di atas
    hapusBST(T);
}
