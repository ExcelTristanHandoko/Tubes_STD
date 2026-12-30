#include <iostream>
#include <string>
#include <limits>
#include "seminar.h"
using namespace std;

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
