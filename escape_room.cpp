#include "escape_room.h"
#include <iostream>
#include <limits>

using namespace std;

// Pointer awal ketiga list
Parent* headParent = nullptr;
Child* headChild = nullptr;
Relation* headRelation = nullptr;

// OPERASI LIST PARENT (ROOM)

void createListParent() {
    headParent = nullptr;
}

// a. Insert Data Room (Parent)
void insertParent() {
    Parent* baru = new Parent;

    cout << "\n=== TAMBAH DATA ROOM ===\n";
    cout << "ID Room       : ";
    cin >> baru->idRoom;

    if (findParent(baru->idRoom) != nullptr) {
        cout << "ID Room sudah digunakan!\n";
        delete baru;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nama Room     : ";
    getline(cin, baru->namaRoom);

    cout << "Tema          : ";
    getline(cin, baru->tema);

    cout << "Batas Waktu (menit) : ";
    cin >> baru->batasWaktu;

    baru->next = nullptr;

    if (headParent == nullptr) {
        headParent = baru;
    } else {
        Parent* bantu = headParent;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }

    cout << "\nData Room berhasil ditambahkan!\n";
}
// b. Insert Data Puzzle (Child)
void insertChild() {
    Child* baru = new Child;

    cout << "\n=== TAMBAH DATA PUZZLE ===\n";
    cout << "ID Puzzle           : ";
    cin >> baru->idPuzzle;

    if (findChild(baru->idPuzzle) != nullptr) {
        cout << "ID Puzzle sudah digunakan!\n";
        delete baru;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nama Puzzle         : ";
    getline(cin, baru->namaPuzzle);

    cout << "Jenis Puzzle        : ";
    getline(cin, baru->jenisPuzzle);

    cout << "Tingkat Kesulitan (1-5) : ";
    cin >> baru->tingkatKesulitan;

    baru->next = nullptr;

    if (headChild == nullptr) {
        headChild = baru;
    } else {
        Child* bantu = headChild;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }

    cout << "\nData Puzzle berhasil ditambahkan!\n";
}
// c. Insert Relasi
void insertRelation() {
    string idRoom, idPuzzle;
    cout << "\n=== TAMBAH RELASI (ROOM - PUZZLE) ===\n";
    cout << "ID Room   : ";
    cin >> idRoom;
    cout << "ID Puzzle : ";
    cin >> idPuzzle;

    Parent* r = findParent(idRoom);
    Child* p = findChild(idPuzzle);

    if (r == nullptr) {
        cout << "Gagal: Room tidak ditemukan!\n";
        return;
    }
    if (p == nullptr) {
        cout << "Gagal: Puzzle tidak ditemukan!\n";
        return;
    }
    if (findRelation(r->idRoom, p->idPuzzle)) {
        cout << "Gagal: Relasi antara Room " << r->idRoom << " dan Puzzle " << p->idPuzzle << " sudah ada!\n";
        return;
    }

    Relation* baru = new Relation;
    baru->room = r;
    baru->puzzle = p;

    cout << "Urutan Puzzle         : ";
    cin >> baru->urutanPuzzle;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Petunjuk (Hint)       : ";
    getline(cin, baru->petunjuk);

    cout << "Estimasi Waktu (menit): ";
    cin >> baru->estimasiWaktu;

    baru->next = nullptr;

    if (headRelation == nullptr) {
        headRelation = baru;
    } else {
        Relation* bantu = headRelation;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }

    cout << "\nRelasi berhasil ditambahkan!\n";
}
// d. Delete Data Room beserta seluruh relasinya
void deleteParent() {
    string idRoom;
    cout << "\n=== HAPUS DATA ROOM ===\n";
    cout << "Masukkan ID Room yang akan dihapus: ";
    cin >> idRoom;

    Parent* curr = headParent;
    Parent* prev = nullptr;

    while (curr != nullptr && curr->idRoom != idRoom) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Room dengan ID " << idRoom << " tidak ditemukan.\n";
        return;
    }

    // Hapus semua relasi yang terhubung dengan Room ini
    Relation* relCurr = headRelation;
    Relation* relPrev = nullptr;
    while (relCurr != nullptr) {
        if (relCurr->room == curr) {
            Relation* hapusRel = relCurr;
            if (relPrev == nullptr) {
                headRelation = relCurr->next;
                relCurr = headRelation;
            } else {
                relPrev->next = relCurr->next;
                relCurr = relPrev->next;
            }
            delete hapusRel;
        } else {
            relPrev = relCurr;
            relCurr = relCurr->next;
        }
    }

    // Hapus node Room dari List Parent
    if (prev == nullptr) {
        headParent = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;

    cout << "Data Room beserta seluruh relasinya berhasil dihapus!\n";
}
// e. Delete Data Puzzle beserta seluruh relasinya
void deleteChild() {
    string idPuzzle;
    cout << "\n=== HAPUS DATA PUZZLE ===\n";
    cout << "Masukkan ID Puzzle yang akan dihapus: ";
    cin >> idPuzzle;

    Child* curr = headChild;
    Child* prev = nullptr;

    while (curr != nullptr && curr->idPuzzle != idPuzzle) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Puzzle dengan ID " << idPuzzle << " tidak ditemukan.\n";
        return;
    }

    // Hapus semua relasi yang terhubung dengan Puzzle ini
    Relation* relCurr = headRelation;
    Relation* relPrev = nullptr;
    while (relCurr != nullptr) {
        if (relCurr->puzzle == curr) {
            Relation* hapusRel = relCurr;
            if (relPrev == nullptr) {
                headRelation = relCurr->next;
                relCurr = headRelation;
            } else {
                relPrev->next = relCurr->next;
                relCurr = relPrev->next;
            }
            delete hapusRel;
        } else {
            relPrev = relCurr;
            relCurr = relCurr->next;
        }
    }

    // Hapus node Puzzle dari List Child
    if (prev == nullptr) {
        headChild = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;

    cout << "Data Puzzle beserta seluruh relasinya berhasil dihapus!\n";
}
// f. Delete Relasi
void deleteRelation() {
    string idRoom, idPuzzle;
    cout << "\n=== HAPUS RELASI ===\n";
    cout << "ID Room   : ";
    cin >> idRoom;
    cout << "ID Puzzle : ";
    cin >> idPuzzle;

    Relation* curr = headRelation;
    Relation* prev = nullptr;

    while (curr != nullptr && !(curr->room->idRoom == idRoom && curr->puzzle->idPuzzle == idPuzzle)) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Relasi antara Room " << idRoom << " dan Puzzle " << idPuzzle << " tidak ditemukan.\n";
        return;
    }

    if (prev == nullptr) {
        headRelation = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;

    cout << "Relasi berhasil dihapus!\n";
}
// g. Find Data Parent (berdasarkan ID atau Nama Room)
Parent* findParent(const string& key) {
    Parent* bantu = headParent;
    while (bantu != nullptr) {
        if (bantu->idRoom == key || bantu->namaRoom == key) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}
// h. Find Data Child (berdasarkan ID atau Nama Puzzle)
Child* findChild(const string& key) {
    Child* bantu = headChild;
    while (bantu != nullptr) {
        if (bantu->idPuzzle == key || bantu->namaPuzzle == key) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}
// i. Find Relasi
bool findRelation(const string& idRoom, const string& idPuzzle) {
    Relation* bantu = headRelation;
    while (bantu != nullptr) {
        if (bantu->room->idRoom == idRoom && bantu->puzzle->idPuzzle == idPuzzle) {
            return true;
        }
        bantu = bantu->next;
    }
    return false;
}
// j. Show All Data Parent
void showAllParent() {
    Parent* bantu = headParent;

    cout << "\n========== DAFTAR ROOM ==========\n";
    if (bantu == nullptr) {
        cout << "Belum ada data Room.\n";
        return;
    }

    while (bantu != nullptr) {
        cout << "\nID Room       : " << bantu->idRoom;
        cout << "\nNama Room     : " << bantu->namaRoom;
        cout << "\nTema          : " << bantu->tema;
        cout << "\nBatas Waktu   : " << bantu->batasWaktu << " menit\n";
        cout << "--------------------------------\n";
        bantu = bantu->next;
    }
}
// k. Show All Data Child
void showAllChild() {
    Child* bantu = headChild;

    cout << "\n========== DAFTAR PUZZLE ==========\n";
    if (bantu == nullptr) {
        cout << "Belum ada data Puzzle.\n";
        return;
    }

    while (bantu != nullptr) {
        cout << "\nID Puzzle         : " << bantu->idPuzzle;
        cout << "\nNama Puzzle       : " << bantu->namaPuzzle;
        cout << "\nJenis Puzzle      : " << bantu->jenisPuzzle;
        cout << "\nTingkat Kesulitan : " << bantu->tingkatKesulitan << "/5\n";
        cout << "-----------------------------------\n";
        bantu = bantu->next;
    }
}
// l. Show Child dari Parent Tertentu
void showChildFromParent() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string key;
    cout << "\n=== TAMPILKAN PUZZLE PADA ROOM TERTENTU ===\n";
    cout << "Masukkan ID atau Nama Room: ";
    getline(cin, key);

    Parent* target = findParent(key);
    if (target == nullptr) {
        cout << "Room tidak ditemukan.\n";
        return;
    }

    cout << "\nRoom: " << target->namaRoom << " (" << target->idRoom << ")\n";
    cout << "Daftar Puzzle:\n";

    Relation* rel = headRelation;
    bool ada = false;
    while (rel != nullptr) {
        if (rel->room == target) {
            ada = true;
            cout << " - [" << rel->puzzle->idPuzzle << "] " << rel->puzzle->namaPuzzle
                 << " (" << rel->puzzle->jenisPuzzle << ", Kesulitan: " << rel->puzzle->tingkatKesulitan << "/5)\n";
            cout << "   Urutan: " << rel->urutanPuzzle
                 << " | Estimasi: " << rel->estimasiWaktu << " menit"
                 << " | Petunjuk: " << rel->petunjuk << "\n";
        }
        rel = rel->next;
    }

    if (!ada) {
        cout << " (Belum ada Puzzle yang terhubung dengan Room ini)\n";
    }
}

// ==========================================
// OPERASI LIST CHILD (PUZZLE) - PIC: Dhea
// ==========================================

void createListChild() {
    headChild = nullptr;
}
// m. Show Parent dari Child Tertentu
void showParentFromChild() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string key;
    cout << "\n=== TAMPILKAN ROOM YANG MENGGUNAKAN PUZZLE TERTENTU ===\n";
    cout << "Masukkan ID atau Nama Puzzle: ";
    getline(cin, key);

    Child* target = findChild(key);
    if (target == nullptr) {
        cout << "Puzzle tidak ditemukan.\n";
        return;
    }

    cout << "\nPuzzle: " << target->namaPuzzle << " (" << target->idPuzzle << ")\n";
    cout << "Digunakan pada Room:\n";

    Relation* rel = headRelation;
    bool ada = false;
    while (rel != nullptr) {
        if (rel->puzzle == target) {
            ada = true;
            cout << " - [" << rel->room->idRoom << "] " << rel->room->namaRoom
                 << " (Tema: " << rel->room->tema << ", Batas: " << rel->room->batasWaktu << " menit)\n";
            cout << "   Urutan: " << rel->urutanPuzzle
                 << " | Estimasi: " << rel->estimasiWaktu << " menit"
                 << " | Petunjuk: " << rel->petunjuk << "\n";
        }
        rel = rel->next;
    }

    if (!ada) {
        cout << " (Puzzle ini belum digunakan di Room mana pun)\n";
    }
}

// OPERASI LIST RELASI

void createListRelation() {
    headRelation = nullptr;
}
// n. Show Setiap Parent beserta Child dan Info Relasinya
void showAllParentWithChild() {
    cout << "\n====== SEMUA ROOM BESERTA PUZZLE & RELASINYA ======\n";
    if (headParent == nullptr) {
        cout << "Belum ada data Room.\n";
        return;
    }

    Parent* p = headParent;
    while (p != nullptr) {
        cout << "\n[" << p->idRoom << "] " << p->namaRoom
             << " | Tema: " << p->tema << " | Batas: " << p->batasWaktu << " menit\n";

        Relation* rel = headRelation;
        bool ada = false;
        while (rel != nullptr) {
            if (rel->room == p) {
                ada = true;
                cout << "   -> [" << rel->puzzle->idPuzzle << "] " << rel->puzzle->namaPuzzle
                     << " (Urutan: " << rel->urutanPuzzle
                     << ", Estimasi: " << rel->estimasiWaktu << " mnt"
                     << ", Petunjuk: " << rel->petunjuk << ")\n";
            }
            rel = rel->next;
        }

        if (!ada) {
            cout << "   -> (Belum memiliki Puzzle)\n";
        }
        p = p->next;
    }
}

// o. Show Setiap Child beserta Parent dan Info Relasinya
void showAllChildWithParent() {
    cout << "\n====== SEMUA PUZZLE BESERTA ROOM & RELASINYA ======\n";
    if (headChild == nullptr) {
        cout << "Belum ada data Puzzle.\n";
        return;
    }

    Child* c = headChild;
    while (c != nullptr) {
        cout << "\n[" << c->idPuzzle << "] " << c->namaPuzzle
             << " | Jenis: " << c->jenisPuzzle << " | Kesulitan: " << c->tingkatKesulitan << "/5\n";

        Relation* rel = headRelation;
        bool ada = false;
        while (rel != nullptr) {
            if (rel->puzzle == c) {
                ada = true;
                cout << "   -> [" << rel->room->idRoom << "] " << rel->room->namaRoom
                     << " (Urutan: " << rel->urutanPuzzle
                     << ", Estimasi: " << rel->estimasiWaktu << " mnt"
                     << ", Petunjuk: " << rel->petunjuk << ")\n";
            }
            rel = rel->next;
        }

        if (!ada) {
            cout << "   -> (Belum digunakan di Room mana pun)\n";
        }
        c = c->next;
    }
}

// ==========================================
// OPERASI COUNT / STATISTIK (TAMBAHAN 100%)
// ==========================================

// p. Count Jumlah Child dari Parent Tertentu - PIC: Az-zahra
int countChildFromParent() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string key;
    cout << "\n=== HITUNG JUMLAH PUZZLE PADA ROOM ===\n";
    cout << "Masukkan ID atau Nama Room: ";
    getline(cin, key);

    Parent* target = findParent(key);
    if (target == nullptr) {
        cout << "Room tidak ditemukan.\n";
        return -1;
    }

    int jumlah = 0;
    Relation* rel = headRelation;
    while (rel != nullptr) {
        if (rel->room == target) {
            jumlah++;
        }
        rel = rel->next;
    }

    cout << "Jumlah Puzzle pada Room " << target->namaRoom
         << " (" << target->idRoom << "): " << jumlah << "\n";
    return jumlah;
}

// q. Count Jumlah Parent dari Child Tertentu - PIC: Dhea
int countParentFromChild() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string key;
    cout << "\n=== HITUNG JUMLAH ROOM UNTUK PUZZLE ===\n";
    cout << "Masukkan ID atau Nama Puzzle: ";
    getline(cin, key);

    Child* target = findChild(key);
    if (target == nullptr) {
        cout << "Puzzle tidak ditemukan.\n";
        return -1;
    }

    int jumlah = 0;
    Relation* rel = headRelation;
    while (rel != nullptr) {
        if (rel->puzzle == target) {
            jumlah++;
        }
        rel = rel->next;
    }

    cout << "Jumlah Room yang menggunakan Puzzle " << target->namaPuzzle
         << " (" << target->idPuzzle << "): " << jumlah << "\n";
    return jumlah;
}

// r. Count Child yang Tidak Memiliki Parent - PIC: Dhea
int countChildWithoutParent() {
    cout << "\n=== HITUNG PUZZLE TANPA ROOM ===\n";
    if (headChild == nullptr) {
        cout << "Belum ada data Puzzle.\n";
        return 0;
    }

    int jumlah = 0;
    Child* c = headChild;
    while (c != nullptr) {
        bool punyaParent = false;
        Relation* rel = headRelation;
        while (rel != nullptr) {
            if (rel->puzzle == c) {
                punyaParent = true;
                break;
            }
            rel = rel->next;
        }

        if (!punyaParent) {
            jumlah++;
            cout << " - [" << c->idPuzzle << "] " << c->namaPuzzle << "\n";
        }
        c = c->next;
    }

    cout << "Total Puzzle yang belum terhubung dengan Room mana pun: " << jumlah << "\n";
    return jumlah;
}

// s. Count Parent yang Tidak Memiliki Child - PIC: Az-zahra
int countParentWithoutChild() {
    cout << "\n=== HITUNG ROOM TANPA PUZZLE ===\n";
    if (headParent == nullptr) {
        cout << "Belum ada data Room.\n";
        return 0;
    }

    int jumlah = 0;
    Parent* p = headParent;
    while (p != nullptr) {
        bool punyaChild = false;
        Relation* rel = headRelation;
        while (rel != nullptr) {
            if (rel->room == p) {
                punyaChild = true;
                break;
            }
            rel = rel->next;
        }

        if (!punyaChild) {
            jumlah++;
            cout << " - [" << p->idRoom << "] " << p->namaRoom << "\n";
        }
        p = p->next;
    }

    cout << "Total Room yang belum memiliki Puzzle: " << jumlah << "\n";
    return jumlah;
}

// t. Edit Relasi (mengganti Child dari Parent tertentu / mengganti Parent dari Child tertentu)
void editRelation() {
    int mode;
    cout << "\n=== EDIT RELASI ===\n";
    cout << "1. Ganti Puzzle pada Room tertentu\n";
    cout << "2. Ganti Room pada Puzzle tertentu\n";
    cout << "Pilih mode (1/2): ";
    cin >> mode;

    if (mode == 1) {
        string idRoom, idPuzzleLama, idPuzzleBaru;
        cout << "ID Room            : ";
        cin >> idRoom;
        cout << "ID Puzzle Lama     : ";
        cin >> idPuzzleLama;
        cout << "ID Puzzle Baru     : ";
        cin >> idPuzzleBaru;

        Relation* rel = headRelation;
        while (rel != nullptr && !(rel->room->idRoom == idRoom && rel->puzzle->idPuzzle == idPuzzleLama)) {
            rel = rel->next;
        }

        if (rel == nullptr) {
            cout << "Relasi lama tidak ditemukan.\n";
            return;
        }

        Child* puzzleBaru = findChild(idPuzzleBaru);
        if (puzzleBaru == nullptr) {
            cout << "Puzzle baru tidak ditemukan.\n";
            return;
        }

        if (findRelation(idRoom, puzzleBaru->idPuzzle)) {
            cout << "Gagal: Room tersebut sudah terhubung dengan Puzzle baru.\n";
            return;
        }

        rel->puzzle = puzzleBaru;

        char ubahInfo;
        cout << "Ingin ubah urutan, petunjuk, & estimasi waktu juga? (y/n): ";
        cin >> ubahInfo;
        if (ubahInfo == 'y' || ubahInfo == 'Y') {
            cout << "Urutan Puzzle Baru    : ";
            cin >> rel->urutanPuzzle;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Petunjuk Baru         : ";
            getline(cin, rel->petunjuk);
            cout << "Estimasi Waktu Baru   : ";
            cin >> rel->estimasiWaktu;
        }

        cout << "Relasi berhasil diperbarui!\n";

    } else if (mode == 2) {
        string idPuzzle, idRoomLama, idRoomBaru;
        cout << "ID Puzzle          : ";
        cin >> idPuzzle;
        cout << "ID Room Lama       : ";
        cin >> idRoomLama;
        cout << "ID Room Baru       : ";
        cin >> idRoomBaru;

        Relation* rel = headRelation;
        while (rel != nullptr && !(rel->room->idRoom == idRoomLama && rel->puzzle->idPuzzle == idPuzzle)) {
            rel = rel->next;
        }

        if (rel == nullptr) {
            cout << "Relasi lama tidak ditemukan.\n";
            return;
        }

        Parent* roomBaru = findParent(idRoomBaru);
        if (roomBaru == nullptr) {
            cout << "Room baru tidak ditemukan.\n";
            return;
        }

        if (findRelation(roomBaru->idRoom, idPuzzle)) {
            cout << "Gagal: Puzzle tersebut sudah terhubung dengan Room baru.\n";
            return;
        }

        rel->room = roomBaru;

        char ubahInfo;
        cout << "Ingin ubah urutan, petunjuk, & estimasi waktu juga? (y/n): ";
        cin >> ubahInfo;
        if (ubahInfo == 'y' || ubahInfo == 'Y') {
            cout << "Urutan Puzzle Baru    : ";
            cin >> rel->urutanPuzzle;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Petunjuk Baru         : ";
            getline(cin, rel->petunjuk);
            cout << "Estimasi Waktu Baru   : ";
            cin >> rel->estimasiWaktu;
        }

        cout << "Relasi berhasil diperbarui!\n";

    } else {
        cout << "Pilihan mode tidak valid.\n";
    }
}
