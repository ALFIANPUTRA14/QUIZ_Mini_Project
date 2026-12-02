#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

//Struktur Data Buku
struct buku {
    string id_buku;
    string judul;
    string pengarang;
    string penerbit;
    int stok;
};

// Struktur Data Peminjaman Buku
struct peminjaman {
    string nama_peminjam;
    string id_buku;
    bool sudah_dikembalikan;
};

// Batas maksimum peminjaman buku
const int MAX_PINJAMAN = 2;
// Nama peminjam tetap
const string NAMA_PEMINJAM = "Siswa 007";

// Fungsi untuk mencetak garis horizontal
void cetak_garis(int panjang) {
    for (int i = 0; i < panjang; i++) {
        cout << "-";
    }
    cout << endl;
}

// Fungsi untuk menampilkan daftar buku
void tampilkan_daftar_buku(const vector<buku>& daftar_buku) {
    cout << "\nDaftar Buku:\n";
    cetak_garis(70);
    cout << left << setw(8) << "ID" << setw(18) << "Judul"
         << setw(18) << "Pengarang" << setw(18) << "Penerbit"
         << setw(8) << "Stok" << endl;
    cetak_garis(70);

    // Tampilkan setiap buku dalam daftar
    for (const auto& b : daftar_buku) {
        cout << left << setw(8) << b.id_buku << setw(18) << b.judul
             << setw(18) << b.pengarang << setw(18) << b.penerbit
             << setw(8) << b.stok << endl;
    }
    cout << endl;
}

// Fungsi untuk menampilkan daftar buku yang sedang dipinjam oleh peminjam
void pinjaman_saya(const vector<buku>& daftar_buku,
                   const vector<peminjaman>& daftar_peminjaman) {
    cout << "\nPeminjam: " << NAMA_PEMINJAM << endl;
    cout << "Daftar Buku yang Sedang Dipinjam:\n";
    cetak_garis(45);
    cout << left << setw(8) << "ID" << setw(18) << "Judul"
         << setw(18) << "Status" << endl;
    cetak_garis(45);

    // Tampilkan hanya buku yang sedang dipinjam oleh peminjam
    bool ada_pinjaman = false;
    for (const auto& p : daftar_peminjaman) {
        if (p.nama_peminjam != NAMA_PEMINJAM || p.sudah_dikembalikan) {
            continue;
        }

        // Cari buku yang sesuai dengan ID buku dalam daftar peminjaman
        for (const auto& b : daftar_buku) {
            if (b.id_buku == p.id_buku) {
                cout << left << setw(8) << b.id_buku << setw(18) << b.judul
                     << setw(18) << "Sedang dipinjam" << endl;
                ada_pinjaman = true;
                break;
            }
        }
    }
    // Jika tidak ada buku yang sedang dipinjam, beri tahu pengguna
    if (!ada_pinjaman) {
        cout << "Tidak ada buku yang sedang dipinjam.\n";
    }
    cout << endl;
}

// Fungsi untuk memeriksa apakah ID buku valid dalam daftar buku
bool id_buku_valid(const vector<buku>& daftar_buku, const string& id_buku) {
    // Periksa setiap buku dalam daftar untuk mencocokkan ID buku
    for (const auto& b : daftar_buku) {
        if (b.id_buku == id_buku) {
            return true;
        }
    }
    return false;
}

// Fungsi untuk memproses peminjaman buku
void pinjam_buku(vector<buku>& daftar_buku,
                 vector<peminjaman>& daftar_peminjaman,
                 const string& nama_peminjam,
                 const string& id_buku) {
    int jumlah_pinjaman = 0;

    // Hitung jumlah buku yang sedang dipinjam oleh peminjam
    for (const auto& p : daftar_peminjaman) {
        if (p.nama_peminjam == nama_peminjam && !p.sudah_dikembalikan) {
            jumlah_pinjaman++;
        }
    }
    // Jika jumlah peminjaman sudah mencapai batas maksimum, tolak peminjaman baru
    if (jumlah_pinjaman >= MAX_PINJAMAN) {
        cout << "Peminjaman ditolak, sudah pinjam 2 buku.\n";
        return;
    }

    // Cari buku yang sesuai dengan ID buku dalam daftar buku
    for (auto& b : daftar_buku) {
        // Jika buku ditemukan, periksa stok dan proses peminjaman
        if (b.id_buku == id_buku) {
            if (b.stok <= 0) {
                cout << "Buku tidak tersedia untuk dipinjam.\n";
                return;
            }
            // Kurangi stok buku dan catat peminjaman baru
            b.stok--;

            // Tambahkan peminjaman baru ke daftar peminjaman
            daftar_peminjaman.push_back({nama_peminjam, id_buku, false});
            cout << "Peminjaman berhasil.\n";
            return;
        }
    }
}

// Fungsi untuk memproses pengembalian buku
void kembalikan_buku(vector<buku>& daftar_buku,
                     vector<peminjaman>& daftar_peminjaman,
                     const string& nama_peminjam,
                     const string& id_buku) {
    
    // Cari peminjaman yang sesuai dengan nama peminjam dan ID buku
    for (auto& p : daftar_peminjaman) {
        if (p.nama_peminjam == nama_peminjam && p.id_buku == id_buku &&
            !p.sudah_dikembalikan) {
            p.sudah_dikembalikan = true;

            // Tambahkan stok buku kembali ke daftar buku
            for (auto& b : daftar_buku) {
                if (b.id_buku == id_buku) {
                    b.stok++;
                    break;
                }
            }

            cout << "Buku berhasil dikembalikan.\n";
            return;
        }
    }
    cout << "Peminjaman buku tersebut tidak ditemukan.\n";
}

// Fungsi untuk menampilkan menu utama
void tampilkan_menu() {
    cout << "\nPilih menu:\n"
         << "T. Lihat tabel buku\n"
         << "S. Lihat buku yang sedang dipinjam\n"
         << "P. Pinjam buku\n"
         << "K. Kembalikan buku\n"
         << "L. Keluar\n";
}

int main() {
    // Inisialisasi daftar buku dengan beberapa buku contoh
    vector<buku> daftar_buku = {
        {"01", "Buku A", "Pengarang A", "Penerbit A", 1},
        {"02", "Buku B", "Pengarang B", "Penerbit B", 0},
        {"03", "Buku C", "Pengarang C", "Penerbit C", 0},
        {"04", "Buku D", "Pengarang D", "Penerbit D", 0},
    };
    // Inisialisasi daftar peminjaman dengan beberapa peminjaman contoh
    vector<peminjaman> daftar_peminjaman = {
        {NAMA_PEMINJAM, "02", false},
        {NAMA_PEMINJAM, "04", false},
    };

    char pilihan;
    cout << "Selamat datang di Perpustakaan sekolah!\n";
    // Jalankan menu utama dalam loop hingga pengguna memilih untuk keluar
    do {
        tampilkan_menu();
        cout << "Masukkan pilihan: ";
        if (!(cin >> pilihan)) {
            cout << "\nInput tidak valid.\n";
            return 1;
        }

        switch (pilihan) {
        case 'T':
        case 't':
            tampilkan_daftar_buku(daftar_buku);
            break;
        case 'S':
        case 's':
            pinjaman_saya(daftar_buku, daftar_peminjaman);
            break;
        case 'P':
        case 'p': {
            string id_buku;
            cout << "Masukkan ID buku yang ingin dipinjam: ";
            if (!(cin >> id_buku)) {
                cout << "\nInput tidak valid.\n";
                return 1;
            }
            if (!id_buku_valid(daftar_buku, id_buku)) {
                cout << "Input tidak valid.\n";
                break;
            }
            pinjam_buku(daftar_buku, daftar_peminjaman, NAMA_PEMINJAM, id_buku);
            break;
        }
        case 'K':
        case 'k': {
            string id_buku;
            cout << "Masukkan ID buku yang ingin dikembalikan: ";
            if (!(cin >> id_buku)) {
                cout << "\nInput tidak valid.\n";
                return 1;
            }
            if (!id_buku_valid(daftar_buku, id_buku)) {
                cout << "Input tidak valid.\n";
                break;
            }
            kembalikan_buku(daftar_buku, daftar_peminjaman, NAMA_PEMINJAM, id_buku);
            break;
        }
        case 'L':
        case 'l':
            cout << "Program ditutup, terima kasih.\n";
            break;
        default:
            cout << "Input tidak valid.\n";
            break;
        }
    } while (pilihan != 'L' && pilihan != 'l'); // Loop akan terus berjalan hingga pengguna memilih untuk keluar

    return 0;
}
