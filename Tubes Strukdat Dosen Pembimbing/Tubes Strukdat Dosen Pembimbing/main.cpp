#include "mll.h" // Memanggil file header ADT Multi Linked List

int main() {
    ListParent L;   // Deklarasi variabel list utama
    createList(L);  // Inisialisasi list agar siap digunakan dalam keadaan kosong

    int pilihan;    // Variabel untuk menyimpan input pilihan menu user
    string nip, namaDosen, nim, namaMhs, judulTA; // Variabel penampung input data

    // Perulangan menu utama: terus berjalan sampai user memilih angka 0
    do {
        cout << "\n=============================================\n";
        cout << "   APLIKASI DATA BIMBINGAN TUGAS AKHIR       \n";
        cout << "=============================================\n";
        cout << "Aturan kuota: mahasiswa maks. 2 dosen pembimbing;\n";
        cout << "              dosen maks. 5 mahasiswa bimbingan.\n";
        cout << "1. Tambah Data Dosen (Parent)\n";
        cout << "2. Tambah Data Mahasiswa & Relasi (Child)\n";
        cout << "3. Hapus Data Dosen\n";
        cout << "4. Hapus Data Mahasiswa\n";
        cout << "5. Tampilkan Semua Data Bimbingan\n";
        cout << "6. Cari Mahasiswa berdasarkan NIP Dosen\n";
        cout << "7. Cari Dosen Pembimbing berdasarkan NIM\n";
        cout << "8. Rekapitulasi Beban Bimbingan (Min/Max)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore(); // Menghapus karakter 'Enter' tersisa di buffer agar getline() tidak terlewat

        // Percabangan untuk mengeksekusi menu sesuai pilihan user
        switch (pilihan) {
            case 1: // Tambah Dosen
                cout << "Masukkan NIP Dosen : ";
                getline(cin, nip);       // Menggunakan getline agar bisa membaca spasi
                cout << "Masukkan Nama Dosen: ";
                getline(cin, namaDosen);
                insertLastDosen(L, alokasiDosen(nip, namaDosen)); // Alokasi lalu masukkan ke list
                break;

            case 2: // Tambah Mahasiswa & Hubungkan ke Dosen
                cout << "Masukkan NIP Dosen Pembimbing : ";
                getline(cin, nip);
                cout << "Masukkan NIM Mahasiswa        : ";
                getline(cin, nim);
                cout << "Masukkan Nama Mahasiswa       : ";
                getline(cin, namaMhs);
                cout << "Masukkan Judul Tugas Akhir    : ";
                getline(cin, judulTA);
                insertFirstMahasiswa(L, nip, alokasiMahasiswa(nim, namaMhs, judulTA));
                break;

            case 3: // Hapus Dosen
                cout << "Masukkan NIP Dosen yang akan dihapus: ";
                getline(cin, nip);
                deleteDosen(L, nip);
                break;

            case 4: // Hapus Mahasiswa
                cout << "Masukkan NIM Mahasiswa yang akan dihapus: ";
                getline(cin, nim);
                deleteMahasiswa(L, nim);
                break;

            case 5: // Lihat Semua Data
                viewAll(L);
                break;

            case 6: // Cari Mahasiswa dari NIP Dosen
                cout << "Masukkan NIP Dosen: ";
                getline(cin, nip);
                viewMahasiswaByDosen(L, nip);
                break;

            case 7: // Cari Dosen dari NIM Mahasiswa
                cout << "Masukkan NIM Mahasiswa: ";
                getline(cin, nim);
                viewDosenByMahasiswa(L, nim);
                break;

            case 8: // Hitung Beban Bimbingan Terbanyak & Tersedikit
                rekapBebanBimbingan(L);
                break;

            case 0: // Keluar Program
                cout << "Program selesai. Terima kasih!\n";
                break;

            default: // Jika user memasukkan angka selain 0-8
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0); // Kondisi berhenti perulangan

    return 0; // Mengakhiri program dengan status sukses
}
