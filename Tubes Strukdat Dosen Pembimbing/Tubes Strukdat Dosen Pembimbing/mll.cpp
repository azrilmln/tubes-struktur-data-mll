#include "mll.h" // Menghubungkan file ini dengan deklarasi di mll.h

// Membuat List Parent dalam kondisi kosong saat program pertama kali berjalan
void createList(ListParent &L) {
    L.first = NULL; // Pointer awal diset NULL (kosong)
    L.last = NULL;  // Pointer akhir diset NULL (kosong)
}

// Memesan memori baru untuk 1 node Dosen dan mengisi datanya
adrParent alokasiDosen(string nip, string nama) {
    adrParent P = new ElmParent; // Alokasi memori dinamis di heap
    P->info.nip = nip;           // Mengisi NIP dosen
    P->info.nama = nama;         // Mengisi Nama dosen
    P->next = NULL;              // Belum terhubung ke dosen setelahnya
    P->prev = NULL;              // Belum terhubung ke dosen sebelumnya
    P->child = NULL;             // Belum memiliki mahasiswa bimbingan
    return P;                    // Mengembalikan alamat memori node dosen yang baru dibuat
}

// Memesan memori baru untuk 1 node Mahasiswa dan mengisi datanya
adrChild alokasiMahasiswa(string nim, string nama, string judulTA) {
    adrChild C = new ElmChild;   // Alokasi memori dinamis di heap
    C->info.nim = nim;           // Mengisi NIM mahasiswa
    C->info.nama = nama;         // Mengisi Nama mahasiswa
    C->info.judulTA = judulTA;   // Mengisi Judul Tugas Akhir
    C->next = NULL;              // Belum terhubung ke mahasiswa berikutnya
    return C;                    // Mengembalikan alamat memori node mahasiswa baru
}

// Mencari node Dosen di List Parent berdasarkan NIP
adrParent searchDosen(ListParent L, string nip) {
    adrParent P = L.first; // Mulai pencarian dari dosen paling pertama
    while (P != NULL) {    // Ulangi selama belum mencapai akhir list
        if (P->info.nip == nip) { // Jika NIP cocok dengan yang dicari
            return P;             // Kembalikan alamat node dosen tersebut
        }
        P = P->next;       // Geser ke node dosen berikutnya
    }
    return NULL;           // Jika sampai akhir tidak ketemu, kembalikan NULL
}

// Mengecek apakah mahasiswa dengan NIM tertentu sudah dibimbing oleh dosen P
bool isMahasiswaInDosen(adrParent P, string nim) {
    adrChild C = P->child; // Mulai dari mahasiswa pertama milik dosen P
    while (C != NULL) {    // Telusuri seluruh list child dosen P
        if (C->info.nim == nim) { // Jika NIM ditemukan di bawah dosen P
            return true;          // Kembalikan nilai benar (sudah terdaftar)
        }
        C = C->next;       // Geser ke node mahasiswa berikutnya
    }
    return false;          // Kembalikan nilai salah (belum terdaftar di dosen ini)
}

// Menghitung sudah berapa dosen yang membimbing mahasiswa dengan NIM tertentu
int hitungJumlahPembimbing(ListParent L, string nim) {
    int count = 0;         // Variabel penghitung dimulai dari 0
    adrParent P = L.first; // Mulai pengecekan dari dosen pertama di List Parent
    while (P != NULL) {    // Cek semua dosen satu per satu
        if (isMahasiswaInDosen(P, nim)) { // Jika dosen P membimbing mahasiswa ini
            count++;                      // Tambah hitungan pembimbing +1
        }
        P = P->next;       // Lanjut cek ke dosen berikutnya
    }
    return count;          // Kembalikan total dosen pembimbing yang ditemukan (0, 1, atau 2)
}

// Menghitung jumlah mahasiswa yang sedang dibimbing oleh dosen P
int hitungJumlahMahasiswa(adrParent P) {
    if (P == NULL) {          // Dosen tidak ada, jumlah mahasiswa nol
        return 0;
    }
    int count = 0;            // Variabel penghitung dimulai dari 0
    adrChild C = P->child;    // Mulai dari mahasiswa pertama milik dosen P
    while (C != NULL) {       // Telusuri seluruh list child dosen P
        count++;              // Tambah hitungan mahasiswa +1
        C = C->next;          // Geser ke node mahasiswa berikutnya
    }
    return count;             // Kembalikan total mahasiswa bimbingan dosen P
}

// Menambahkan data dosen baru di urutan paling AKHIR (Insert Last - DLL)
void insertLastDosen(ListParent &L, adrParent P) {
    // Validasi 1: Cek agar tidak ada NIP dosen yang ganda/duplikat
    if (searchDosen(L, P->info.nip) != NULL) {
        cout << "[Gagal] NIP Dosen sudah terdaftar!\n";
        delete P; // Hapus memori yang terlanjur dialokasikan agar tidak bocor (memory leak)
        return;   // Batalkan proses insert
    }

    // Jika List Parent masih kosong
    if (L.first == NULL) {
        L.first = P; // Node P menjadi elemen pertama
        L.last = P;  // Node P sekaligus menjadi elemen terakhir
    } else {
        // Jika List Parent sudah ada isinya
        P->prev = L.last; // Pointer prev node baru menunjuk ke elemen terakhir lama
        L.last->next = P; // Pointer next elemen terakhir lama menunjuk ke node baru
        L.last = P;       // Update pointer last list menjadi node baru P
    }
    cout << "[Sukses] Data dosen berhasil ditambahkan.\n";
}

// Menambahkan mahasiswa & relasi bimbingan di urutan paling AWAL (Insert First - SLL)
void insertFirstMahasiswa(ListParent &L, string nipDosen, adrChild C) {
    // Validasi 1: Pastikan dosen pembimbing tujuan ada di dalam List Parent
    adrParent P = searchDosen(L, nipDosen);
    if (P == NULL) {
        cout << "[Gagal] Dosen dengan NIP " << nipDosen << " tidak ditemukan!\n";
        delete C; // Hapus memori node mahasiswa
        return;
    }

    // Validasi 2: Pastikan mahasiswa belum terdaftar dua kali di dosen yang sama
    if (isMahasiswaInDosen(P, C->info.nim)) {
        cout << "[Gagal] Mahasiswa sudah terdaftar pada dosen ini!\n";
        delete C;
        return;
    }

    // Validasi 3: Aturan akademik -> 1 mahasiswa maksimal hanya boleh punya 2 pembimbing
    if (hitungJumlahPembimbing(L, C->info.nim) >= 2) {
        cout << "[Gagal] Mahasiswa sudah memiliki maksimal 2 dosen pembimbing!\n";
        delete C;
        return;
    }

    // Validasi 4: Aturan akademik -> 1 dosen maksimal hanya boleh membimbing 5 mahasiswa
    if (hitungJumlahMahasiswa(P) >= 5) {
        cout << "[Gagal] Dosen " << P->info.nama << " sudah mencapai batas maksimal 5 mahasiswa bimbingan!\n";
        delete C; // Hapus memori node mahasiswa agar tidak bocor (memory leak)
        return;
    }

    // Proses Insert First ke dalam Single Linked List Child milik dosen P
    C->next = P->child; // Node baru menunjuk ke node mahasiswa pertama yang lama
    P->child = C;       // Pointer child milik dosen P sekarang menunjuk ke node baru C
    cout << "[Sukses] Mahasiswa berhasil ditambahkan ke bimbingan dosen " << P->info.nama << ".\n";
}

// Menghapus data dosen beserta SELURUH data mahasiswa di bawah bimbingannya
void deleteDosen(ListParent &L, string nip) {
    // Cari dosen yang akan dihapus
    adrParent P = searchDosen(L, nip);
    if (P == NULL) {
        cout << "[Gagal] Dosen tidak ditemukan!\n";
        return;
    }

    // LANGKAH 1: Hapus semua node di List Child (mahasiswa) milik dosen P terlebih dahulu
    adrChild C = P->child;
    while (C != NULL) {
        adrChild temp = C; // Simpan alamat node yang akan dihapus
        C = C->next;       // Geser ke node berikutnya sebelum dihapus
        delete temp;       // Bebaskan memori node mahasiswa
    }
    P->child = NULL;       // Pastikan pointer child dosen sudah kosong

    // LANGKAH 2: Putuskan dan hapus node dosen P dari Doubly Linked List Parent
    if (P == L.first && P == L.last) {
        // Kondisi 1: Dosen P adalah satu-satunya elemen di list
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        // Kondisi 2: Dosen P berada di posisi paling awal (Delete First)
        L.first = P->next;   // Geser first ke elemen kedua
        L.first->prev = NULL;// Putuskan hubungan prev ke elemen lama
    } else if (P == L.last) {
        // Kondisi 3: Dosen P berada di posisi paling akhir (Delete Last)
        L.last = P->prev;    // Geser last ke elemen sebelum terakhir
        L.last->next = NULL; // Putuskan hubungan next ke elemen lama
    } else {
        // Kondisi 4: Dosen P berada di tengah-tengah list (Delete After)
        P->prev->next = P->next; // Sambungkan elemen sebelum P ke elemen setelah P
        P->next->prev = P->prev; // Sambungkan elemen setelah P ke elemen sebelum P
    }

    delete P; // Bebaskan memori node dosen
    cout << "[Sukses] Data dosen dan seluruh relasi bimbingannya berhasil dihapus.\n";
}

// Menghapus mahasiswa tertentu dari SEMUA dosen yang membimbingnya
void deleteMahasiswa(ListParent &L, string nim) {
    adrParent P = L.first; // Mulai pengecekan dari dosen pertama
    bool found = false;    // Penanda apakah mahasiswa ditemukan

    // Telusuri seluruh dosen di List Parent (karena mahasiswa bisa ada di 2 dosen)
    while (P != NULL) {
        adrChild C = P->child; // Pointer pencari di List Child
        adrChild prevC = NULL; // Pointer penyimpan node sebelumnya (untuk menyambung SLL)

        while (C != NULL) {
            if (C->info.nim == nim) {
                found = true;      // Tandai bahwa data ditemukan
                adrChild temp = C; // Simpan node yang akan dihapus

                if (prevC == NULL) {
                    // Jika node yang dihapus adalah elemen pertama di List Child
                    P->child = C->next;
                    C = P->child;
                } else {
                    // Jika node yang dihapus berada di tengah atau akhir List Child
                    prevC->next = C->next;
                    C = prevC->next;
                }
                delete temp; // Bebaskan memori node mahasiswa
            } else {
                // Jika NIM tidak cocok, lanjut geser ke node mahasiswa berikutnya
                prevC = C;
                C = C->next;
            }
        }
        P = P->next; // Lanjut periksa ke dosen berikutnya
    }

    if (found) {
        cout << "[Sukses] Data mahasiswa dengan NIM " << nim << " berhasil dihapus dari semua pembimbing.\n";
    } else {
        cout << "[Gagal] Mahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
    }
}

// Menampilkan seluruh dosen beserta daftar mahasiswa bimbingannya masing-masing
void viewAll(ListParent L) {
    if (L.first == NULL) {
        cout << "Data bimbingan masih kosong.\n";
        return;
    }

    adrParent P = L.first; // Mulai dari dosen pertama
    while (P != NULL) {
        cout << "\n========================================\n";
        cout << "Dosen : " << P->info.nama << " (NIP: " << P->info.nip << ")\n";
        cout << "Daftar Mahasiswa Bimbingan:\n";

        adrChild C = P->child; // Masuk ke daftar mahasiswa milik dosen P
        if (C == NULL) {
            cout << "  - Belum ada mahasiswa bimbingan.\n";
        } else {
            int no = 1;
            while (C != NULL) {
                cout << "  " << no++ << ". [" << C->info.nim << "] " << C->info.nama
                     << " - Judul: " << C->info.judulTA << "\n";
                C = C->next; // Lanjut ke mahasiswa berikutnya
            }
        }
        P = P->next; // Lanjut ke dosen berikutnya
    }
}

// Mencari dan menampilkan daftar mahasiswa berdasarkan NIP dosen tertentu
void viewMahasiswaByDosen(ListParent L, string nip) {
    adrParent P = searchDosen(L, nip); // Cari dosennya dulu
    if (P == NULL) {
        cout << "Dosen tidak ditemukan.\n";
        return;
    }

    cout << "\nMahasiswa Bimbingan Dosen " << P->info.nama << ":\n";
    adrChild C = P->child;
    if (C == NULL) {
        cout << "- Tidak ada mahasiswa bimbingan.\n";
        return;
    }

    // Tampilkan semua child milik dosen P
    while (C != NULL) {
        cout << "- " << C->info.nim << " | " << C->info.nama << " (" << C->info.judulTA << ")\n";
        C = C->next;
    }
}

// Mencari dan menampilkan siapa saja dosen pembimbing dari NIM mahasiswa tertentu
void viewDosenByMahasiswa(ListParent L, string nim) {
    adrParent P = L.first;
    bool found = false;

    cout << "\nDosen Pembimbing untuk NIM " << nim << ":\n";
    // Telusuri setiap dosen, lalu cek apakah mahasiswa tersebut ada di daftar bimbingannya
    while (P != NULL) {
        if (isMahasiswaInDosen(P, nim)) {
            cout << "- " << P->info.nama << " (NIP: " << P->info.nip << ")\n";
            found = true;
        }
        P = P->next;
    }

    if (!found) {
        cout << "- Mahasiswa tidak ditemukan atau belum memiliki pembimbing.\n";
    }
}

// Menghitung jumlah bimbingan tiap dosen dan menentukan beban terbanyak & tersedikit
void rekapBebanBimbingan(ListParent L) {
    if (L.first == NULL) {
        cout << "Data dosen kosong.\n";
        return;
    }

    adrParent P = L.first;
    adrParent maxDosen = P; // Menyimpan alamat dosen dengan bimbingan terbanyak
    adrParent minDosen = P; // Menyimpan alamat dosen dengan bimbingan tersedikit
    int maxCount = -1;      // Nilai awal pembanding maksimum
    int minCount = 999999;  // Nilai awal pembanding minimum

    cout << "\n=== REKAPITULASI BEBAN BIMBINGAN ===\n";
    while (P != NULL) {
        // Hitung jumlah mahasiswa bimbingan dosen P memakai fungsi helper
        int count = hitungJumlahMahasiswa(P);

        cout << "- " << P->info.nama << " (" << P->info.nip << ") : " << count << " mahasiswa\n";

        // Update dosen dengan bimbingan terbanyak jika ditemukan jumlah yang lebih besar
        if (count > maxCount) {
            maxCount = count;
            maxDosen = P;
        }
        // Update dosen dengan bimbingan tersedikit jika ditemukan jumlah yang lebih kecil
        if (count < minCount) {
            minCount = count;
            minDosen = P;
        }
        P = P->next; // Lanjut ke dosen berikutnya
    }

    // Tampilkan hasil akhir rekapitulasi
    cout << "\nBimbingan Terbanyak : " << maxDosen->info.nama << " (" << maxCount << " mahasiswa)\n";
    cout << "Bimbingan Tersedikit: " << minDosen->info.nama << " (" << minCount << " mahasiswa)\n";
}
