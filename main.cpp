#include "escape_room.h"
#include <iostream>
#include <limits>

using namespace std;

int main() {
    createListParent();
    createListChild();
    createListRelation();

    int pilihan;

    do {
        cout << "\n=============================================\n";
        cout << "  SISTEM PENGELOLAAN ESCAPE ROOM (FINAL 100%)\n";
        cout << "=============================================\n";
        cout << "--- DATA ROOM (PARENT) ---\n";
        cout << " 1. Tambah Room\n";
        cout << " 2. Hapus Room\n";
        cout << " 3. Cari Room (ID / Nama)\n";
        cout << " 4. Tampilkan Semua Room\n";
        cout << " 5. Tampilkan Puzzle dari Room Tertentu\n";
        cout << "--- DATA PUZZLE (CHILD) ---\n";
        cout << " 6. Tambah Puzzle\n";
        cout << " 7. Hapus Puzzle\n";
        cout << " 8. Cari Puzzle (ID / Nama)\n";
        cout << " 9. Tampilkan Semua Puzzle\n";
        cout << "10. Tampilkan Room dari Puzzle Tertentu\n";
        cout << "--- RELASI (ROOM <-> PUZZLE) ---\n";
        cout << "11. Tambah Relasi\n";
        cout << "12. Hapus Relasi\n";
        cout << "13. Cek Relasi Room & Puzzle\n";
        cout << "14. Tampilkan Semua Room beserta Puzzle-nya\n";
        cout << "15. Tampilkan Semua Puzzle beserta Room-nya\n";
        cout << "16. Edit Relasi\n";
        cout << "--- STATISTIK / HITUNG DATA ---\n";
        cout << "17. Hitung Jumlah Puzzle pada Room Tertentu\n";
        cout << "18. Hitung Jumlah Room pada Puzzle Tertentu\n";
        cout << "19. Hitung Puzzle Tanpa Room\n";
        cout << "20. Hitung Room Tanpa Puzzle\n";
        cout << " 0. Keluar\n";
        cout << "---------------------------------------------\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                insertParent();
                break;
            case 2:
                deleteParent();
                break;
            case 3: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string key;
                cout << "Masukkan ID atau Nama Room: ";
                getline(cin, key);
                Parent* hasil = findParent(key);
                if (hasil != nullptr) {
                    cout << "\nRoom ditemukan!\n";
                    cout << "ID Room     : " << hasil->idRoom << "\n";
                    cout << "Nama Room   : " << hasil->namaRoom << "\n";
                    cout << "Tema        : " << hasil->tema << "\n";
                    cout << "Batas Waktu : " << hasil->batasWaktu << " menit\n";
                } else {
                    cout << "\nRoom tidak ditemukan.\n";
                }
                break;
            }
            case 4:
                showAllParent();
                break;
            case 5:
                showChildFromParent();
                break;
            case 6:
                insertChild();
                break;
            case 7:
                deleteChild();
                break;
            case 8: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string key;
                cout << "Masukkan ID atau Nama Puzzle: ";
                getline(cin, key);
                Child* hasil = findChild(key);
                if (hasil != nullptr) {
                    cout << "\nPuzzle ditemukan!\n";
                    cout << "ID Puzzle         : " << hasil->idPuzzle << "\n";
                    cout << "Nama Puzzle       : " << hasil->namaPuzzle << "\n";
                    cout << "Jenis Puzzle      : " << hasil->jenisPuzzle << "\n";
                    cout << "Tingkat Kesulitan : " << hasil->tingkatKesulitan << "/5\n";
                } else {
                    cout << "\nPuzzle tidak ditemukan.\n";
                }
                break;
            }
            case 9:
                showAllChild();
                break;
            case 10:
                showParentFromChild();
                break;
            case 11:
                insertRelation();
                break;
            case 12:
                deleteRelation();
                break;
            case 13: {
                string idR, idP;
                cout << "Masukkan ID Room   : ";
                cin >> idR;
                cout << "Masukkan ID Puzzle : ";
                cin >> idP;
                if (findRelation(idR, idP)) {
                    cout << "\nRelasi DITEMUKAN: Room " << idR << " menggunakan Puzzle " << idP << ".\n";
                } else {
                    cout << "\nRelasi TIDAK ditemukan.\n";
                }
                break;
            }
            case 14:
                showAllParentWithChild();
                break;
            case 15:
                showAllChildWithParent();
                break;
            case 16:
                editRelation();
                break;
            case 17:
                countChildFromParent();
                break;
            case 18:
                countParentFromChild();
                break;
            case 19:
                countChildWithoutParent();
                break;
            case 20:
                countParentWithoutChild();
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
