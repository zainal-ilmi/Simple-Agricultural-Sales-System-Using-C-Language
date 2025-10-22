#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_BARANG 100
#define FILENAME "inventaris.csv"
#define MAX_ID 1000  // Max ID yang bisa digunakan

// Struktur data untuk barang
typedef struct {
    int id;
    char nama[50];
    float harga;
    int stok;
} Barang;

// Variabel global untuk menyimpan daftar barang
Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0;
int idStatus[MAX_ID];  // Array untuk melacak ID yang sudah terpakai

// Fungsi untuk mengatur warna teks
void setColor(int color) {
    switch (color) {
        case 9: printf("\033[1;34m"); break; // Blue
        case 10: printf("\033[1;32m"); break; // Green
        case 12: printf("\033[1;31m"); break; // Red
        case 7: printf("\033[0m"); break;    // Reset to default
        default: printf("\033[0m"); break;
    }
}

//Fungsi untuk menghapus terminal screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Fungsi untuk memuat data dari file
void muatDariFile() {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        // Jika file tidak ada, buat file baru
        file = fopen(FILENAME, "w");
        if (file) fclose(file);
        return;
    }

    // Reset jumlah barang dan ID status sebelum memuat
    jumlahBarang = 0;
    for (int i = 0; i < MAX_ID; i++) {
        idStatus[i] = 0;  // Menandakan ID belum digunakan
    }

    // Membaca data dari file
    while (jumlahBarang < MAX_BARANG &&
           fscanf(file, "%d,%49[^,],%f,%d\n",
                  &daftarBarang[jumlahBarang].id,
                  daftarBarang[jumlahBarang].nama,
                  &daftarBarang[jumlahBarang].harga,
                  &daftarBarang[jumlahBarang].stok) == 4) {
        idStatus[daftarBarang[jumlahBarang].id] = 1;  // Tandai ID sudah terpakai
        jumlahBarang++;
    }

    fclose(file);
}

// Fungsi untuk menyimpan data ke file
void simpanKeFile() {
    FILE *file = fopen(FILENAME, "w");
    if (!file) {
        printf("Gagal menyimpan data!\n");
        return;
    }

    // Menulis setiap barang ke file dalam format CSV
    for (int i = 0; i < jumlahBarang; i++) {
        fprintf(file, "%d,%s,%.2f,%d\n",
                daftarBarang[i].id,
                daftarBarang[i].nama,
                daftarBarang[i].harga,
                daftarBarang[i].stok);
    }

    fclose(file);
}

// Fungsi untuk mencari ID yang belum terpakai
int cariIdKosong() {
    for (int i = 1; i < MAX_ID; i++) {  // Mulai dari 1 untuk menghindari ID 0
        if (idStatus[i] == 0) {
            return i;  // ID kosong ditemukan
        }
    }
    return -1;  // Tidak ada ID kosong
}

// Fungsi untuk menambah barang
void tambahBarang() {
    if (jumlahBarang >= MAX_BARANG) {
        setColor(12);
        printf("Daftar barang penuh!\n");
        setColor(7);
        return;
    }

    Barang *b = &daftarBarang[jumlahBarang];

    // Cari ID yang kosong
    int idBaru = cariIdKosong();
    if (idBaru == -1) {
        setColor(12);
        printf("Tidak ada ID kosong yang tersedia!\n");
        setColor(7);
        return;
    }

    b->id = idBaru;  // Gunakan ID kosong yang ditemukan
    idStatus[b->id] = 1;  // Tandai ID sebagai terpakai

    clearScreen();
    setColor(9);
    printf("==============================================\n");
    printf("            Menu Tambah Barang\n");
    printf("==============================================\n");
    setColor(7);

    printf("Nama Barang: ");
    scanf(" %[^\n]", b->nama);

    printf("Harga Barang: ");
    scanf("%f", &b->harga);

    printf("Stok Barang: ");
    scanf("%d", &b->stok);

    jumlahBarang++;
    simpanKeFile();

    setColor(10);
    printf("\nBarang berhasil ditambahkan dengan ID: %d\n", b->id);
    setColor(7);

    printf("\nTekan Enter untuk kembali ke menu utama...");
    getchar();
    getchar();
    clearScreen();
}

// Fungsi untuk hapus barang
void hapusBarang() {
    int id;

    clearScreen();
    setColor(9);
    printf("==============================================\n");
    printf("             Menu Hapus Barang\n");
    printf("==============================================\n");
    setColor(7);

    printf("Masukkan ID barang yang ingin dihapus: ");
    scanf("%d", &id);

    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].id == id) {
            // Geser elemen-elemen setelahnya
            for (int j = i; j < jumlahBarang - 1; j++) {
                daftarBarang[j] = daftarBarang[j + 1];
            }
            jumlahBarang--;
            idStatus[id] = 0;
            simpanKeFile();
            setColor(10);
            printf("Barang berhasil dihapus!\n");
            setColor(7);

            printf("\nTekan Enter untuk kembali ke menu utama...");
            getchar();
            getchar();
            clearScreen();
            return;
        }
    }
    setColor(12);
    printf("Barang tidak ditemukan!\n");
    setColor(7);

    printf("\nTekan Enter untuk kembali ke menu utama...");
    getchar();
    getchar();
    clearScreen();
}

// Fungsi untuk mengurutkan barang
void urutkanBarang() {
    int pilihan;

    clearScreen();
    setColor(9);
    printf("==============================================\n");
    printf("              Urutkan Barang\n");
    printf("==============================================\n");
    setColor(7);

    printf("Urutkan berdasarkan:\n");
    printf("1. Harga\n");
    printf("2. Stok\n");
    printf("3. ID \n");
    printf("Masukkan pilihan: ");
    scanf("%d", &pilihan);

    for (int i = 0; i < jumlahBarang - 1; i++) {
        for (int j = 0; j < jumlahBarang - i - 1; j++) {
            int kondisi = 0;
            if (pilihan == 1) {
                kondisi = daftarBarang[j].harga > daftarBarang[j + 1].harga;
            } else if (pilihan == 2) {
                kondisi = daftarBarang[j].stok > daftarBarang[j + 1].stok;
            } else if (pilihan == 3) {
                kondisi = daftarBarang[j].id > daftarBarang[j + 1].id;
            }

            if (kondisi) {
                Barang temp = daftarBarang[j];
                daftarBarang[j] = daftarBarang[j + 1];
                daftarBarang[j + 1] = temp;
            }
        }
    }

    simpanKeFile();
    setColor(10);
    printf("Barang berhasil diurutkan!\n");
    setColor(7);

    printf("\nTekan Enter untuk kembali ke menu utama...");
    getchar();
    getchar();
    clearScreen();
}

int hitungTotalStokRekursif(int index) {
    if (index < 0) {
        return 0;
    }
    return daftarBarang[index].stok + hitungTotalStokRekursif(index - 1);
}

// Fungsi untuk menghitung total stok
void hitungStok() {
    clearScreen();

    if (jumlahBarang == 0) {
        setColor(12);
        printf("Tidak ada barang dalam inventaris untuk dihitung stoknya.\n");
        setColor(7);
    } else {
        int totalStok = hitungTotalStokRekursif(jumlahBarang - 1);
        setColor(9);
        printf("==============================================\n");
        printf("              Menu Total Stok\n");
        printf("==============================================\n");
        setColor(10);
        printf("Total stok: %d\n", totalStok);
        setColor(7);
    }

    printf("\nTekan Enter untuk kembali ke menu utama...");
    getchar();
    getchar();
    clearScreen();
}

// Fungsi untuk menampilkan barang
void tampilkanBarang() {
    int pilihan;

    do {
        clearScreen();
        setColor(9);
        printf("====================================================\n");
        printf("              Menu Tampilkan Barang\n");
        printf("====================================================\n");
        setColor(7);

        printf("1. Tampilkan Semua Barang\n");
        printf("2. Cari Barang Berdasarkan ID\n");
        printf("3. Cari Barang Berdasarkan Nama\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("====================================================\n");
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                // Menampilkan semua barang
                clearScreen();
                setColor(9);
                printf("====================================================\n");
                printf("               Daftar Semua Barang\n");
                printf("====================================================\n");
                setColor(7);

                printf("%-5s %-20s %-15s %-15s\n", "ID", "Nama Barang", "Harga Barang", "Stok Barang");
                printf("----------------------------------------------------\n");

                for (int i = 0; i < jumlahBarang; i++) {
                    printf("%-5d %-20s %-15.2f %-15d\n",
                           daftarBarang[i].id,
                           daftarBarang[i].nama,
                           daftarBarang[i].harga,
                           daftarBarang[i].stok);
                }

                printf("\nTekan Enter untuk kembali...");
                getchar();
                getchar();
                break;

            case 2: {
                // Cari barang berdasarkan ID
                int id;
                clearScreen();
                setColor(9);
                printf("====================================================\n");
                printf("            Cari Barang Berdasarkan ID\n");
                printf("====================================================\n");
                setColor(7);

                printf("Masukkan ID Barang: ");
                scanf("%d", &id);

                int ditemukan = 0;
                for (int i = 0; i < jumlahBarang; i++) {
                    if (daftarBarang[i].id == id) {
                        printf("\nBarang Ditemukan:\n");
                        printf("%-5s %-20s %-15s %-15s\n", "ID", "Nama Barang", "Harga Barang", "Stok Barang");
                        printf("----------------------------------------------------\n");
                        printf("%-5d %-20s %-15.2f %-15d\n",
                               daftarBarang[i].id,
                               daftarBarang[i].nama,
                               daftarBarang[i].harga,
                               daftarBarang[i].stok);
                        ditemukan = 1;
                        break;
                    }
                }

                if (!ditemukan) {
                    setColor(12);
                    printf("\nBarang dengan ID %d tidak ditemukan.\n", id);
                    setColor(7);
                }

                printf("\nTekan Enter untuk kembali...");
                getchar();
                getchar();
                break;
            }

            case 3: {
                // Cari barang berdasarkan nama
                char nama[50];
                clearScreen();
                setColor(9);
                printf("====================================================\n");
                printf("            Cari Barang Berdasarkan Nama\n");
                printf("====================================================\n");
                setColor(7);

                printf("Masukkan Nama Barang: ");
                scanf(" %[^\n]", nama);


                int ditemukan = 0;
                printf("\nHasil Pencarian:\n");
                printf("%-5s %-20s %-15s %-15s\n", "ID", "Nama Barang", "Harga Barang", "Stok Barang");
                printf("----------------------------------------------------\n");

                for (int i = 0; i < jumlahBarang; i++) {
                    if (strstr(daftarBarang[i].nama, nama) != NULL) {
                        printf("%-5d %-20s %-15.2f %-15d\n",
                               daftarBarang[i].id,
                               daftarBarang[i].nama,
                               daftarBarang[i].harga,
                               daftarBarang[i].stok);
                        ditemukan = 1;
                    }
                }

                if (!ditemukan) {
                    setColor(12);
                    printf("\nTidak ada barang dengan nama yang mengandung '%s'.\n", nama);
                    setColor(7);
                }

                printf("\nTekan Enter untuk kembali...");
                getchar();
                getchar();
                break;
            }

            case 0:
                // Kembali ke menu utama
                break;

            default:
                setColor(12);
                printf("\nPilihan tidak valid!\n");
                setColor(7);
                printf("\nTekan Enter untuk kembali...");
                getchar();
                getchar();
                break;
        }
    } while (pilihan != 0);

    clearScreen();
}
// Fungsi utama
int main() {

    muatDariFile();

    int pilihan;
    do {
        clearScreen();  // Bersihkan layar sebelum menampilkan menu utama
        setColor(9);
        printf("_______________________________________________\n");
        printf("===== Selamat Datang Di Program Kelompok 4 ====\n");
        printf("_______________________________________________\n");
        setColor(7);

        printf(" Anggota :\n");
        setColor(10);
        printf(" - Dhio Rizqi N.S           (23081010277)\n");
        printf(" - M. Zainal Ilmi           (23081010072)\n");
        printf(" - Nasywah Aulia            (23081010205)\n");
        printf(" - Ailsa Farah              (23081010212)\n");
        setColor(7);

        setColor(9);
        printf("==============================================\n");
        setColor(9);
        printf("\n==============================================\n");
        printf("       Sistem Penjualan Toko Pertanian\n");
        printf("                 Menu Utama\n");
        printf("==============================================\n");

        setColor(7);

        printf("1. Tambah Barang\n");
        printf("2. Hapus Barang\n");
        printf("3. Urutkan Barang\n");
        printf("4. Hitung Total Stok\n");
        printf("5. Tampilkan Barang\n");
        printf("6. Keluar\n");
        printf("==============================================\n");

        setColor(7);

        printf("==============================================\n");

        printf("Masukkan Opsi: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1: tambahBarang(); break;
            case 2: hapusBarang(); break;
            case 3: urutkanBarang(); break;
            case 4: hitungStok(); break;
            case 5: tampilkanBarang(); break;
            case 6: printf("Terima kasih telah menggunakan aplikasi ini.\n"); break;
            default: printf("Pilihan tidak valid!\n"); break;
        }
    } while (pilihan != 6);

    return 0;
}
