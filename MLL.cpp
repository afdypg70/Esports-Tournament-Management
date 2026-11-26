#include <iostream>
#include "MLL.h"

using namespace std;

// ==========================================
// OPERASI WAJIB PARENT LIST
// ==========================================

void createList(ListParent &L) {
    L.first = nullptr;
}

adrParent createParent(string namaTurnamen, string game, long long prizePool) {
    adrParent P = new elmParent;
    P->info.namaTurnamen = namaTurnamen;
    P->info.game = game;
    P->info.prizePool = prizePool;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrParent findParent(ListParent L, string namaTurnamen) {
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->info.namaTurnamen == namaTurnamen) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void insertParent(ListParent &L, adrParent P) {
    if (P == nullptr) return;

    if (findParent(L, P->info.namaTurnamen) != nullptr) {
        cout << "[Gagal] Turnamen '" << P->info.namaTurnamen << "' sudah terdaftar.\n";
        delete P;
        return;
    }

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "[Sukses] Turnamen '" << P->info.namaTurnamen << "' berhasil ditambahkan.\n";
}

void deleteAllChild(adrParent P) {
    if (P == nullptr) return;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        adrChild temp = C;
        C = C->next;
        delete temp;
    }
    P->firstChild = nullptr;
}

bool deleteParent(ListParent &L, string namaTurnamen) {
    if (L.first == nullptr) {
        cout << "[Gagal] Daftar turnamen masih kosong.\n";
        return false;
    }

    adrParent target = nullptr;

    // Kasus 1: Elemen pertama yang dihapus
    if (L.first->info.namaTurnamen == namaTurnamen) {
        target = L.first;
        L.first = target->next;
    } else {
        // Kasus 2: Elemen di tengah atau akhir
        adrParent prev = L.first;
        adrParent curr = L.first->next;
        while (curr != nullptr && curr->info.namaTurnamen != namaTurnamen) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) {
            cout << "[Gagal] Turnamen '" << namaTurnamen << "' tidak ditemukan.\n";
            return false;
        }
        target = curr;
        prev->next = curr->next;
    }

    target->next = nullptr;
    deleteAllChild(target);
    delete target;
    cout << "[Sukses] Turnamen '" << namaTurnamen << "' beserta seluruh pertandingannya dihapus.\n";
    return true;
}

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data turnamen masih kosong.\n";
        return;
    }

    cout << "\n=== DAFTAR TURNAMEN ESPORTS ===\n";
    adrParent P = L.first;
    int no = 1;
    while (P != nullptr) {
        cout << no++ << ". " << P->info.namaTurnamen
             << " | Game: " << P->info.game
             << " | Prize Pool: $" << P->info.prizePool << "\n";
        P = P->next;
    }
}

// ==========================================
// OPERASI WAJIB CHILD LIST
// ==========================================

adrChild createChild(string idMatch, string timA, string timB, int skorA, int skorB, string status) {
    adrChild C = new elmChild;
    C->info.idMatch = idMatch;
    C->info.timA = timA;
    C->info.timB = timB;
    C->info.skorA = skorA;
    C->info.skorB = skorB;
    C->info.status = status;
    C->next = nullptr;
    return C;
}

adrChild findChild(adrParent P, string idMatch) {
    if (P == nullptr) return nullptr;

    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.idMatch == idMatch) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr) {
        cout << "[Gagal] Parent turnamen tidak valid.\n";
        if (C != nullptr) delete C;
        return;
    }
    if (C == nullptr) return;

    if (findChild(P, C->info.idMatch) != nullptr) {
        cout << "[Gagal] ID Match '" << C->info.idMatch << "' sudah ada di turnamen ini.\n";
        delete C;
        return;
    }

    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
    cout << "[Sukses] Pertandingan '" << C->info.idMatch << "' ditambahkan ke " << P->info.namaTurnamen << ".\n";
}

bool deleteChild(adrParent P, string idMatch) {
    if (P == nullptr) {
        cout << "[Gagal] Turnamen tidak ditemukan.\n";
        return false;
    }
    if (P->firstChild == nullptr) {
        cout << "[Gagal] Turnamen '" << P->info.namaTurnamen << "' belum memiliki pertandingan.\n";
        return false;
    }

    adrChild target = nullptr;

    // Kasus 1: Child pertama yang dihapus
    if (P->firstChild->info.idMatch == idMatch) {
        target = P->firstChild;
        P->firstChild = target->next;
    } else {
        // Kasus 2: Child di tengah atau akhir
        adrChild prev = P->firstChild;
        adrChild curr = P->firstChild->next;
        while (curr != nullptr && curr->info.idMatch != idMatch) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) {
            cout << "[Gagal] Pertandingan '" << idMatch << "' tidak ditemukan pada turnamen ini.\n";
            return false;
        }
        target = curr;
        prev->next = curr->next;
    }

    target->next = nullptr;
    delete target;
    cout << "[Sukses] Pertandingan '" << idMatch << "' dihapus dari " << P->info.namaTurnamen << ".\n";
    return true;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Turnamen tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Daftar Pertandingan: " << P->info.namaTurnamen << " ---\n";
    if (P->firstChild == nullptr) {
        cout << "Belum ada pertandingan terdaftar pada turnamen ini.\n";
        return;
    }

    adrChild C = P->firstChild;
    while (C != nullptr) {
        cout << "[" << C->info.idMatch << "] "
             << C->info.timA << " (" << C->info.skorA << ") vs ("
             << C->info.skorB << ") " << C->info.timB
             << " | Status: " << C->info.status << "\n";
        C = C->next;
    }
}

// ==========================================
// OPERASI WAJIB MENAMPILKAN SEMUA DATA
// ==========================================

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "\nStruktur Multi Linked List masih kosong.\n";
        return;
    }

    cout << "\n======================================================\n";
    cout << "       DATA LENGKAP TURNAMEN & PERTANDINGAN (MLL)     \n";
    cout << "======================================================\n";

    adrParent P = L.first;
    int idxParent = 1;
    while (P != nullptr) {
        cout << idxParent++ << ". TURNAMEN : " << P->info.namaTurnamen
             << " (" << P->info.game << " - $" << P->info.prizePool << ")\n";

        if (P->firstChild == nullptr) {
            cout << "   -> [Keterangan] Belum ada pertandingan terdaftar.\n";
        } else {
            adrChild C = P->firstChild;
            while (C != nullptr) {
                cout << "   -> [" << C->info.idMatch << "] "
                     << C->info.timA << " " << C->info.skorA << " - "
                     << C->info.skorB << " " << C->info.timB
                     << " (" << C->info.status << ")\n";
                C = C->next;
            }
        }
        cout << "------------------------------------------------------\n";
        P = P->next;
    }
}

// ==========================================
// FITUR TAMBAHAN (NILAI PLUS)
// ==========================================

int countChild(adrParent P) {
    if (P == nullptr) return 0;
    int total = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        total++;
        C = C->next;
    }
    return total;
}

void updateMatchScore(adrParent P, string idMatch, int skorA, int skorB) {
    if (P == nullptr) {
        cout << "[Gagal] Turnamen tidak ditemukan.\n";
        return;
    }
    adrChild C = findChild(P, idMatch);
    if (C == nullptr) {
        cout << "[Gagal] Pertandingan '" << idMatch << "' tidak ditemukan.\n";
        return;
    }

    C->info.skorA = skorA;
    C->info.skorB = skorB;
    C->info.status = "Finished";

    cout << "[Sukses] Skor diperbarui: " << C->info.timA << " " << skorA
         << " - " << skorB << " " << C->info.timB << ". ";
    if (skorA > skorB) {
        cout << "Pemenang: " << C->info.timA << "\n";
    } else if (skorB > skorA) {
        cout << "Pemenang: " << C->info.timB << "\n";
    } else {
        cout << "Hasil: Seri (Draw)\n";
    }
}

void findTeamHistory(ListParent L, string namaTim) {
    if (L.first == nullptr) {
        cout << "Data turnamen masih kosong.\n";
        return;
    }

    cout << "\n=== RIWAYAT PERTANDINGAN TIM: " << namaTim << " ===\n";
    bool found = false;
    adrParent P = L.first;
    while (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            if (C->info.timA == namaTim || C->info.timB == namaTim) {
                found = true;
                cout << "- [" << P->info.namaTurnamen << "] "
                     << C->info.idMatch << ": "
                     << C->info.timA << " (" << C->info.skorA << ") vs ("
                     << C->info.skorB << ") " << C->info.timB
                     << " [" << C->info.status << "]\n";
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!found) {
        cout << "Tidak ditemukan catatan pertandingan untuk tim '" << namaTim << "'.\n";
    }
}

void rekapitulasiTurnamen(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data turnamen masih kosong.\n";
        return;
    }

    int totalTurnamen = 0;
    int totalMatchGlobal = 0;
    long long totalPrizePool = 0;

    cout << "\n=== REKAPITULASI STATISTIK TURNAMEN ===\n";
    adrParent P = L.first;
    while (P != nullptr) {
        totalTurnamen++;
        totalPrizePool += P->info.prizePool;

        int matchCount = countChild(P);
        int finishedCount = 0;
        adrChild C = P->firstChild;
        while (C != nullptr) {
            if (C->info.status == "Finished") {
                finishedCount++;
            }
            C = C->next;
        }
        totalMatchGlobal += matchCount;

        double persen = (matchCount == 0) ? 0.0 : (double(finishedCount) / matchCount) * 100.0;
        cout << "- " << P->info.namaTurnamen
             << " | Total Match: " << matchCount
             << " | Selesai: " << finishedCount
             << " (" << persen << "%)\n";

        P = P->next;
    }
    cout << "-----------------------------------------\n";
    cout << "Total Turnamen Aktif : " << totalTurnamen << "\n";
    cout << "Total Pertandingan   : " << totalMatchGlobal << "\n";
    cout << "Total Prize Pool     : $" << totalPrizePool << "\n";
}
