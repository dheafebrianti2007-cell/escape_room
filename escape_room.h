#ifndef ESCAPE_ROOM_H
#define ESCAPE_ROOM_H

#include <string>
using namespace std;


struct Parent {
    string idRoom;
    string namaRoom;
    string tema;
    int batasWaktu;
    Parent* next;
};

struct Child {
    string idPuzzle;
    string namaPuzzle;
    string jenisPuzzle;
    int tingkatKesulitan;
    Child* next;
};

struct Relation {
    Parent* room;       // Pointer ke node Parent
    Child* puzzle;      // Pointer ke node Child
    int urutanPuzzle;
    string petunjuk;
    int estimasiWaktu;
    Relation* next;     // Pointer ke relasi berikutnya
};

// Pointer awal masing-masing list
extern Parent* headParent;
extern Child* headChild;
extern Relation* headRelation;

// Operasi List Parent (room)
void createListParent();
void insertParent();
void deleteParent();
Parent* findParent(const string& idRoom);
void showAllParent();
void showChildFromParent();
int countChildFromParent();
int countParentWithoutChild();

// Operasi List Child (puzzle)
void createListChild();
void insertChild();
void deleteChild();
Child* findChild(const string& idPuzzle);
void showAllChild();
void showParentFromChild();
int countParentFromChild();
int countChildWithoutParent();

// Operasi List Relasi
void createListRelation();
void insertRelation();
void deleteRelation();
bool findRelation(const string& idRoom, const string& idPuzzle);
void showAllParentWithChild();
void showAllChildWithParent();
void editRelation();

#endif

