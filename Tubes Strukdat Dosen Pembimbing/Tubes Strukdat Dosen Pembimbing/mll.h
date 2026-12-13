// Header guard: mencegah file header di-include lebih dari satu kali saat kompilasi
#ifndef MLL_H
#define MLL_H

#include <iostream> // Library standar untuk input/output (cin, cout)
#include <string>   // Library untuk menggunakan tipe data teks (string)
using namespace std;

// =========================================================================
// 1. DEFINISI STRUKTUR DATA CHILD (MAHASISWA - SINGLE LINKED LIST)
// =========================================================================

// Struct untuk menyimpan data informasi utama mahasiswa
struct Mahasiswa {
    string nim;     // Nomor Induk Mahasiswa (sebagai ID unik)
    string nama;    // Nama lengkap mahasiswa
    string judulTA; // Judul Tugas Akhir mahasiswa
};

// Membuat alias pointer bernama 'adrChild' yang menunjuk ke 'struct ElmChild'
typedef struct ElmChild *adrChild;

// Struct Node (Elemen) untuk List Child (SLL)
struct ElmChild {
    Mahasiswa info; // Menyimpan data mahasiswa di dalam node
    adrChild next;  // Pointer yang menunjuk ke node mahasiswa berikutnya (arah maju saja)
};

// =========================================================================
// 2. DEFINISI STRUKTUR DATA PARENT (DOSEN - DOUBLY LINKED LIST)
// =========================================================================

// Struct untuk menyimpan data informasi utama dosen pembimbing
struct Dosen {
    string nip;  // Nomor Induk Pegawai dosen (sebagai ID unik)
    string nama; // Nama lengkap beserta gelar dosen
};

// Membuat alias pointer bernama 'adrParent' yang menunjuk ke 'struct ElmParent'
typedef struct ElmParent *adrParent;

// Struct Node (Elemen) untuk List Parent (DLL)
struct ElmParent {
    Dosen info;     // Menyimpan data dosen di dalam node
    adrParent next; // Pointer yang menunjuk ke node dosen berikutnya
    adrParent prev; // Pointer yang menunjuk ke node dosen sebelumnya (dua arah)
    adrChild child; // Pointer penghubung ke node PERTAMA dari daftar mahasiswa bimbingan dosen ini
};

// Struct utama pembungkus List Parent (Doubly Linked List)
struct ListParent {
    adrParent first; // Menunjuk ke elemen dosen paling awal di list
    adrParent last;  // Menunjuk ke elemen dosen paling akhir di list
};

// =========================================================================
// 3. DEKLARASI PROTOTYPE FUNGSI & PROSEDUR (ADT)
// =========================================================================

// Fungsi & Prosedur Dasar (Inisialisasi & Alokasi Memori)
void createList(ListParent &L);
adrParent alokasiDosen(string nip, string nama);
adrChild alokasiMahasiswa(string nim, string nama, string judulTA);

// Fungsi Pencarian & Validasi Aturan Akademik
adrParent searchDosen(ListParent L, string nip);
bool isMahasiswaInDosen(adrParent P, string nim);
int hitungJumlahPembimbing(ListParent L, string nim);
int hitungJumlahMahasiswa(adrParent P);

// Prosedur Penambahan Data (Insert)
void insertLastDosen(ListParent &L, adrParent P);
void insertFirstMahasiswa(ListParent &L, string nipDosen, adrChild C);

// Prosedur Penghapusan Data (Delete)
void deleteDosen(ListParent &L, string nip);
void deleteMahasiswa(ListParent &L, string nim);

// Prosedur Penampilan Data & Analisis Beban (View)
void viewAll(ListParent L);
void viewMahasiswaByDosen(ListParent L, string nip);
void viewDosenByMahasiswa(ListParent L, string nim);
void rekapBebanBimbingan(ListParent L);

#endif // Akhir dari header guard
