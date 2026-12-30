#include <iostream>
#include <string>
#include <limits>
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

// ---------- Input dan menu ----------

void bersihkanInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void isiDataContoh(MLL& L, NodeBST*& T) {
    tambahPeserta(L, T, "20260001", "Aditya Pratama", "Universitas Nusantara");
    tambahPeserta(L, T, "20260002", "Bella Maharani", "Institut Teknologi Surabaya");
    tambahPeserta(L, T, "20260003", "Citra Lestari", "Universitas Nusantara");
    tambahPeserta(L, T, "20260004", "Dimas Saputra", "Politeknik Negeri");
    tambahPeserta(L, T, "20260005", "Eka Wulandari", "Universitas Merdeka");

    tambahSesi(L, "S001", "Pengantar Kecerdasan Buatan", "Dr. Andi Wijaya",
               "Aula 1", 3, "09:00", "10:30");
    tambahSesi(L, "S002", "Keamanan Aplikasi Web", "Rina Puspita",
               "Ruang 201", 4, "10:00", "11:30");
    tambahSesi(L, "S003", "Analisis Data dengan Python", "Budi Santoso",
               "Ruang 202", 5, "11:00", "12:30");
    tambahSesi(L, "S004", "Pengembangan Basis Data", "Nadia Putri",
               "Ruang 203", 4, "13:00", "14:30");

    daftarKeSesi(L, "20260001", "S001");
    daftarKeSesi(L, "20260002", "S001");
    daftarKeSesi(L, "20260003", "S001");
    daftarKeSesi(L, "20260001", "S003");
    daftarKeSesi(L, "20260004", "S003");
}

void menuUtama(MLL& L, NodeBST*& T) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n========== SISTEM PENDAFTARAN SEMINAR ==========\n";
        cout << "1. Tambah peserta\n";
        cout << "2. Tambah sesi\n";
        cout << "3. Daftarkan peserta ke sesi\n";
        cout << "4. Hapus pendaftaran peserta\n";
        cout << "5. Check-in peserta (BST)\n";
        cout << "6. Tampilkan peserta\n";
        cout << "7. Tampilkan sesi\n";
        cout << "8. Tampilkan sesi terpopuler\n";
        cout << "9. Tampilkan sesi di bawah kuota minimal\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        bersihkanInput();

        if (pilihan == 1) {
            string nim, nama, instansi;
            cout << "NIM/ID: "; getline(cin, nim);
            cout << "Nama: "; getline(cin, nama);
            cout << "Instansi: "; getline(cin, instansi);
            if (tambahPeserta(L, T, nim, nama, instansi)) {
                cout << "Peserta berhasil ditambahkan.\n";
            } else {
                cout << "Gagal: NIM kosong atau sudah terdaftar.\n";
            }
        } else if (pilihan == 2) {
            string kode, judul, pembicara, ruang, mulai, selesai;
            int kuota;
            cout << "Kode sesi: "; getline(cin, kode);
            cout << "Judul: "; getline(cin, judul);
            cout << "Pembicara: "; getline(cin, pembicara);
            cout << "Ruang: "; getline(cin, ruang);
            cout << "Kuota: "; cin >> kuota; bersihkanInput();
            cout << "Waktu mulai (HH:MM): "; getline(cin, mulai);
            cout << "Waktu selesai (HH:MM): "; getline(cin, selesai);
            if (tambahSesi(L, kode, judul, pembicara, ruang,
                           kuota, mulai, selesai)) {
                cout << "Sesi berhasil ditambahkan.\n";
            } else {
                cout << "Gagal: kode duplikat, kuota, atau format waktu tidak valid.\n";
            }
        } else if (pilihan == 3) {
            string nim, kode;
            cout << "NIM/ID peserta: "; getline(cin, nim);
            cout << "Kode sesi: "; getline(cin, kode);
            Peserta* p = cariPesertaList(L, nim);
            Sesi* s = cariSesi(L, kode);
            if (p == nullptr || s == nullptr) {
                cout << "Peserta atau sesi tidak ditemukan.\n";
            } else if (hitungPendaftarSesi(L, s) >= s->kuota) {
                cout << "Pendaftaran ditolak: kuota sesi penuh.\n";
            } else if (pesertaSudahIkut(p, s)) {
                cout << "Pendaftaran ditolak: peserta sudah terdaftar pada sesi.\n";
            } else if (jadwalBentrok(p, s)) {
                cout << "Pendaftaran ditolak: jadwal bertabrakan.\n";
            } else if (daftarKeSesi(L, nim, kode)) {
                cout << "Pendaftaran berhasil.\n";
            } else {
                cout << "Pendaftaran gagal.\n";
            }
        } else if (pilihan == 4) {
            string nim, kode;
            cout << "NIM/ID peserta: "; getline(cin, nim);
            cout << "Kode sesi: "; getline(cin, kode);
            if (hapusPendaftaran(L, nim, kode)) {
                cout << "Pendaftaran berhasil dihapus.\n";
            } else {
                cout << "Pendaftaran tidak ditemukan.\n";
            }
        } else if (pilihan == 5) {
            string nim, kode;
            cout << "NIM/ID peserta: "; getline(cin, nim);
            cout << "Kode sesi untuk check-in: "; getline(cin, kode);
            if (cariPesertaBST(T, nim) == nullptr) {
                cout << "Peserta tidak ditemukan pada BST.\n";
            } else if (checkInPeserta(L, T, nim, kode)) {
                cout << "Check-in berhasil.\n";
            } else {
                cout << "Check-in gagal. Pastikan peserta terdaftar pada sesi dan belum check-in.\n";
            }
        } else if (pilihan == 6) {
            tampilPeserta(L);
        } else if (pilihan == 7) {
            tampilSesi(L);
        } else if (pilihan == 8) {
            tampilSesiPopuler(L);
        } else if (pilihan == 9) {
            int ambang;
            cout << "Masukkan jumlah minimal pendaftar: ";
            cin >> ambang;
            bersihkanInput();
            if (ambang >= 0) {
                tampilSesiBelumKuotaMinimal(L, ambang);
            } else {
                cout << "Ambang minimal tidak boleh negatif.\n";
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
}

// ---------- Dealokasi memori ----------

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

    // Hapus BST secara postorder tanpa menghapus Peserta lagi.
    // Pointer dataPeserta di BST hanya referensi ke node MLL.
    // Pada tahap ini node peserta MLL sudah dihapus, sehingga hanya node BST yang dihapus.
    // Gunakan fungsi rekursif lokal melalui lambda.
    auto hapusBST = [&](auto&& self, NodeBST* node) -> void {
        if (node != nullptr) {
            self(self, node->kiri);
            self(self, node->kanan);
            delete node;
        }
    };
    hapusBST(hapusBST, T);
    T = nullptr;
}

int main() {
    MLL seminar;
    NodeBST* indeksPeserta = nullptr;
    inisialisasiMLL(seminar);

    int gunakanContoh = 0;
    cout << "Muat data contoh? (1 = Ya, 0 = Tidak): ";
    cin >> gunakanContoh;
    bersihkanInput();

    if (gunakanContoh == 1) {
        isiDataContoh(seminar, indeksPeserta);
        cout << "Data contoh berhasil dimuat.\n";
    }

    menuUtama(seminar, indeksPeserta);
    hapusSemuaData(seminar, indeksPeserta);
    cout << "Program selesai.\n";
    return 0;
}
