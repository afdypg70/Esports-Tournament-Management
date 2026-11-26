#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>

using namespace std;

// ==========================================
// 1. DEFINISI ABSTRACT DATA TYPE (ADT) MLL
// ==========================================

struct Turnamen {
    string namaTurnamen;
    string game;
    long long prizePool;
};

struct Pertandingan {
    string idMatch;
    string timA;
    string timB;
    int skorA;
    int skorB;
    string status; // "Scheduled" atau "Finished"
};

typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;

struct elmChild {
    Pertandingan info;
    adrChild next;
};

struct elmParent {
    Turnamen info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
    adrParent first;
};

// ==========================================
// 2. DEKLARASI OPERASI WAJIB PARENT LIST
// ==========================================

void createList(ListParent &L);
adrParent createParent(string namaTurnamen, string game, long long prizePool);
void insertParent(ListParent &L, adrParent P);
bool deleteParent(ListParent &L, string namaTurnamen);
adrParent findParent(ListParent L, string namaTurnamen);
void printParent(ListParent L);

// ==========================================
// 3. DEKLARASI OPERASI WAJIB CHILD LIST
// ==========================================

adrChild createChild(string idMatch, string timA, string timB, int skorA, int skorB, string status);
void insertChild(adrParent P, adrChild C);
bool deleteChild(adrParent P, string idMatch);
adrChild findChild(adrParent P, string idMatch);
void printChild(adrParent P);

// ==========================================
// 4. DEKLARASI OPERASI TRAVERSAL & TAMBAHAN
// ==========================================

void printAll(ListParent L);
void deleteAllChild(adrParent P);
int countChild(adrParent P);
void updateMatchScore(adrParent P, string idMatch, int skorA, int skorB);
void findTeamHistory(ListParent L, string namaTim);
void rekapitulasiTurnamen(ListParent L);

#endif // MLL_H_INCLUDED
