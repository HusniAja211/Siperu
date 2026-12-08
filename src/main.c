#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_DATA 100
#define FILE_DATA "data/ruangan.txt"

/* Struktur data untuk menyimpan satu slot jadwal ruangan */
typedef struct {
    char kodeRuangan[15];   // Contoh: "FIK-403"
    char gedung[25];        // Contoh: "Gedung FIK"
    int kapasitas;          // Contoh: 40
    char tanggal[15];       // Format: "YYYY-MM-DD", contoh: "2026-12-01"
    int jamMulai;           // Jam mulai (0 - 24), contoh: 8
    int jamSelesai;         // Jam selesai (0 - 24), contoh: 10
    int status;             // 1 = Tersedia, 0 = Terpakai
    char keterangan[50];    // "-" jika kosong, atau nama kegiatan
} SlotRuangan;

SlotRuangan daftarRuangan[MAX_DATA];
int jumlahData = 0;

/* Membersihkan sisa karakter Enter di keyboard agar input berikutnya tidak terlewati */
void bersihkanInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Menyimpan array daftarRuangan ke file data/ruangan.txt */
void simpanDataKeFile(void) {
    FILE *fp = fopen(FILE_DATA, "w");
    if (fp == NULL) {
        printf("[Peringatan] Gagal membuka %s. Pastikan folder 'data' ada.\n", FILE_DATA);
        return;
    }

    for (int i = 0; i < jumlahData; i++) {
        fprintf(fp, "%s|%s|%d|%s|%d|%d|%d|%s\n",
                daftarRuangan[i].kodeRuangan,
                daftarRuangan[i].gedung,
                daftarRuangan[i].kapasitas,
                daftarRuangan[i].tanggal,
                daftarRuangan[i].jamMulai,
                daftarRuangan[i].jamSelesai,
                daftarRuangan[i].status,
                daftarRuangan[i].keterangan);
    }
    fclose(fp);
}

/* Membaca data langsung dari file data/ruangan.txt saat program mulai */
void muatDataDariFile(void) {
    FILE *fp = fopen(FILE_DATA, "r");
    if (fp == NULL) {
        printf("[Peringatan] File %s tidak ditemukan! Pastikan file sudah dibuat.\n", FILE_DATA);
        return;
    }

    jumlahData = 0;
    /* %[^|] artinya membaca teks sampai bertemu tanda pemisah '|' */
    while (jumlahData < MAX_DATA &&
           fscanf(fp, " %14[^|]|%24[^|]|%d|%14[^|]|%d|%d|%d|%49[^\n]",
                  daftarRuangan[jumlahData].kodeRuangan,
                  daftarRuangan[jumlahData].gedung,
                  &daftarRuangan[jumlahData].kapasitas,
                  daftarRuangan[jumlahData].tanggal,
                  &daftarRuangan[jumlahData].jamMulai,
                  &daftarRuangan[jumlahData].jamSelesai,
                  &daftarRuangan[jumlahData].status,
                  daftarRuangan[jumlahData].keterangan) == 8) {
        jumlahData++;
    }
    fclose(fp);
}

/* =========================================================================
 * ALGORITMA 1: INSERTION SORT
 * ========================================================================= */
void urutkanBerdasarkanWaktu(SlotRuangan data[], int n) {
    for (int i = 1; i < n; i++) {
        SlotRuangan temp = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].jamMulai > temp.jamMulai) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = temp;
    }
}

void urutkanBerdasarkanKode(SlotRuangan data[], int n) {
    for (int i = 1; i < n; i++) {
        SlotRuangan temp = data[i];
        int j = i - 1;

        while (j >= 0 && strcmp(data[j].kodeRuangan, temp.kodeRuangan) > 0) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = temp;
    }
}

/* =========================================================================
 * ALGORITMA 2: BINARY SEARCH (Mencari 1 kode ruangan, data harus urut kode)
 * ========================================================================= */
int cariRuanganBinary(SlotRuangan data[], int n, char targetKode[]) {
    int kiri = 0;
    int kanan = n - 1;

    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;
        int hasilBanding = strcmp(data[tengah].kodeRuangan, targetKode);

        if (hasilBanding == 0) {
            return tengah; // Ketemu di indeks 'tengah'
        } else if (hasilBanding < 0) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }
    return -1; // Tidak ditemukan
}

/* =========================================================================
 * ALGORITMA 3: LINEAR SEARCH (Menyaring semua ruangan kosong sesuai kriteria)
 * ========================================================================= */
void cariRuanganTersediaLinear(SlotRuangan data[], int n,
                               char cariTanggal[], int cariMulai,
                               int cariSelesai, int minKapasitas) {
    int jumlahKetemu = 0;

    printf("\nHasil Pencarian Ruangan Kosong:\n");
    for (int i = 0; i < n; i++) {
        if (data[i].status == 1 &&
            strcmp(data[i].tanggal, cariTanggal) == 0 &&
            data[i].kapasitas >= minKapasitas &&
            data[i].jamMulai <= cariMulai &&
            data[i].jamSelesai >= cariSelesai) {

            printf("- [Slot #%d] %s (%s) | Kapasitas: %d | %s (%02d:00 - %02d:00)\n",
                   i + 1,
                   data[i].kodeRuangan,
                   data[i].gedung,
                   data[i].kapasitas,
                   data[i].tanggal,
                   data[i].jamMulai,
                   data[i].jamSelesai);
            jumlahKetemu++;
        }
    }

    if (jumlahKetemu == 0) {
        printf("Tidak ada ruangan kosong yang memenuhi kriteria.\n");
    }
}

//  ALGORITMA 4: FUNGSI REKURSIF (Menghitung total jam kosong suatu ruangan)
int hitungTotalJamKosong(SlotRuangan data[], int n, int indeks, char targetKode[]) {
    /* Base case: berhenti jika sudah mengecek semua data */
    if (indeks == n) {
        return 0;
    }

    int jamSlotIni = 0;
    if (strcmp(data[indeks].kodeRuangan, targetKode) == 0 && data[indeks].status == 1) {
        jamSlotIni = data[indeks].jamSelesai - data[indeks].jamMulai;
    }

    /* Recursive case: jumlahkan jam slot ini dengan sisa slot berikutnya */
    return jamSlotIni + hitungTotalJamKosong(data, n, indeks + 1, targetKode);
}

//  TAMPILAN & MENU PROGRAM CLI
void tampilkanSemuaJadwal(void) {
    if (jumlahData == 0) {
        printf("\nData jadwal kosong.\n");
        return;
    }

    printf("\n%-3s | %-10s | %-18s | %-4s | %-10s | %-11s | %-8s | %s\n",
           "No", "Kode", "Gedung", "Kap", "Tanggal", "Jam", "Status", "Keterangan");
    printf("-------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlahData; i++) {
        printf("%-3d | %-10s | %-18s | %-4d | %-10s | %02d:00-%02d:00 | %-8s | %s\n",
               i + 1,
               daftarRuangan[i].kodeRuangan,
               daftarRuangan[i].gedung,
               daftarRuangan[i].kapasitas,
               daftarRuangan[i].tanggal,
               daftarRuangan[i].jamMulai,
               daftarRuangan[i].jamSelesai,
               daftarRuangan[i].status == 1 ? "Tersedia" : "Terpakai",
               daftarRuangan[i].keterangan);
    }
}

void ajukanPeminjaman(void) {
    tampilkanSemuaJadwal();
    if (jumlahData == 0) return;
    int nomor;
    printf("\nPilih nomor slot yang ingin dipinjam (1-%d): ", jumlahData);
    if (scanf("%d", &nomor) != 1 || nomor < 1 || nomor > jumlahData) {
        bersihkanInput();
        printf("Nomor slot tidak valid.\n");
        return;
    }
    int idx = nomor - 1;
    if (daftarRuangan[idx].status == 0) {
        printf("Gagal! Ruangan %s sudah terpakai (%s).\n",
               daftarRuangan[idx].kodeRuangan, daftarRuangan[idx].keterangan);
        return;
    }
    bersihkanInput();
    printf("Masukkan nama kegiatan: ");
    fgets(daftarRuangan[idx].keterangan,
        sizeof(daftarRuangan[idx].keterangan), stdin);
    int panjang = (int)strlen(daftarRuangan[idx].keterangan);
    if (panjang > 0 &&
        daftarRuangan[idx].keterangan[panjang - 1] == '\n') {
        daftarRuangan[idx].keterangan[panjang - 1] = '\0';
    }
    /* Validasi nama kegiatan */
    if (strlen(daftarRuangan[idx].keterangan) == 0) {
        printf("Error: Nama kegiatan tidak boleh kosong.\n");
        return;
    }
    daftarRuangan[idx].status = 0;
    simpanDataKeFile();
    printf("Berhasil! Peminjaman ruangan %s telah disimpan.\n",
        daftarRuangan[idx].kodeRuangan);
}

int main(void) {
    muatDataDariFile();

    /* Menggunakan <time.h> untuk menampilkan waktu sistem saat program dibuka */
    time_t sekarang = time(NULL);

    int pilihan = -1;
    do {
        printf("\n============================================================\n");
        printf("  SISTEM INFORMASI PENJADWALAN RUANGAN KAMPUS (SIPERU)\n");
        printf("  Waktu Akses: %s", ctime(&sekarang));
        printf("============================================================\n");
        printf("1. Tampilkan Semua Jadwal Ruangan\n");
        printf("2. Urutkan Jadwal (Insertion Sort)\n");
        printf("3. Cari Ruangan (Linear Search & Binary Search)\n");
        printf("4. Hitung Total Jam Kosong Ruangan (Rekursif)\n");
        printf("5. Ajukan Peminjaman Ruangan (Booking)\n");
        printf("0. Simpan & Keluar\n");
        printf("Pilihan menu: ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanInput();
            pilihan = -1;
        }

        switch (pilihan) {
            case 1:
                tampilkanSemuaJadwal();
                break;

            case 2: {
                int mode;
                printf("\nUrutkan berdasarkan (1 = Jam Mulai, 2 = Kode Ruangan): ");
                scanf("%d", &mode);

                switch (mode) {
                    case 1:
                        urutkanBerdasarkanWaktu(daftarRuangan, jumlahData);
                        tampilkanSemuaJadwal();
                        break;
                    case 2:
                        urutkanBerdasarkanKode(daftarRuangan, jumlahData);
                        tampilkanSemuaJadwal();
                        break;
                    default:
                        printf("Pilihan mode tidak valid.\n");
                        break;
                }
                break;
            }

            case 3: {
                int sub;
                printf("\n1. Cari Ruangan Kosong (Linear Search)\n");
                printf("2. Cek Detail Kode Ruangan (Binary Search)\n");
                printf("Pilih jenis pencarian (1/2): ");
                scanf("%d", &sub);

                switch (sub) {
                    case 1: {
                        char cariTanggal[15];
                        int cariMulai, cariSelesai, minKapasitas;

                        printf("Tanggal (YYYY-MM-DD) : ");
                        scanf("%14s", cariTanggal);
                        printf("Jam Mulai (0-24)     : ");
                        scanf("%d", &cariMulai);
                        printf("Jam Selesai (0-24)   : ");
                        scanf("%d", &cariSelesai);
                        printf("Kapasitas Minimal    : ");
                        scanf("%d", &minKapasitas);

                        if (cariMulai < 0 || cariMulai >= 24 ||
                            cariSelesai <= 0 || cariSelesai > 24 ||
                            cariSelesai <= cariMulai) {

                            printf("Error: Rentang jam tidak valid.\n");
                            printf("Jam mulai harus 0-24 dan jam selesai 0-24.\n");
                        } else {
                            cariRuanganTersediaLinear(daftarRuangan, jumlahData,
                                                      cariTanggal, cariMulai,
                                                      cariSelesai, minKapasitas);
                        }
                        break;
                    }

                    case 2: {
                        char targetKode[15];
                        printf("Masukkan Kode Ruangan (huruf besar, misal FIK-403): ");
                        scanf("%14s", targetKode);

                        /* Syarat Binary Search: data harus diurutkan terlebih dahulu */
                        urutkanBerdasarkanKode(daftarRuangan, jumlahData);
                        int idx = cariRuanganBinary(daftarRuangan, jumlahData, targetKode);

                        if (idx != -1) {
                            printf("\nData Ditemukan:\n");
                            printf("Kode      : %s\n", daftarRuangan[idx].kodeRuangan);
                            printf("Gedung    : %s\n", daftarRuangan[idx].gedung);
                            printf("Kapasitas : %d orang\n", daftarRuangan[idx].kapasitas);
                            printf("Jadwal    : %s (%02d:00 - %02d:00)\n",
                                   daftarRuangan[idx].tanggal,
                                   daftarRuangan[idx].jamMulai,
                                   daftarRuangan[idx].jamSelesai);
                            printf("Status    : %s\n",
                                   daftarRuangan[idx].status == 1 ? "Tersedia" : "Terpakai");
                        } else {
                            printf("Ruangan '%s' tidak ditemukan.\n", targetKode);
                        }
                        break;
                    }

                    default:
                        printf("Pilihan tidak valid.\n");
                        break;
                }
                break;
            }

            case 4: {
                char targetKode[15];
                printf("\nMasukkan Kode Ruangan (misal FIK-403): ");
                scanf("%14s", targetKode);

                int totalJam = hitungTotalJamKosong(daftarRuangan, jumlahData, 0, targetKode);
                printf("Total jam kosong ruangan %s: %d jam\n", targetKode, totalJam);
                break;
            }

            case 5:
                ajukanPeminjaman();
                break;

            case 0:
                simpanDataKeFile();
                printf("Data tersimpan di %s. Program selesai.\n", FILE_DATA);
                break;

            default:
                printf("Pilihan menu tidak valid.\n");
                break;
        }

    } while (pilihan != 0);

    return 0;
}

