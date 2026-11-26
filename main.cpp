#include <iostream>
#include "MLL.h"

using namespace std;

void loadDataUji(ListParent &L) {
    // Minimal 3 Parent & 5 Child + 1 Parent kosong untuk menguji printAll()
    adrParent t1 = createParent("VCT Masters Tokyo", "Valorant", 1000000);
    adrParent t2 = createParent("MPL ID Season 14", "Mobile Legends", 336500);
    adrParent t3 = createParent("The International 2026", "Dota 2", 2500000);

    insertParent(L, t1);
    insertParent(L, t2);
    insertParent(L, t3);

    insertChild(t1, createChild("M01", "Paper Rex", "Fnatic", 2, 1, "Finished"));
    insertChild(t1, createChild("M02", "Evil Geniuses", "DRX", 2, 0, "Finished"));
    insertChild(t1, createChild("M03", "Paper Rex", "Evil Geniuses", 0, 0, "Scheduled"));

    insertChild(t2, createChild("M11", "ONIC Esports", "RRQ Hoshi", 2, 1, "Finished"));
    insertChild(t2, createChild("M12", "Alter Ego", "Bigetron Alpha", 0, 0, "Scheduled"));
}

int main() {
    ListParent L;
    createList(L);

    int pilihan;
    do {
        cout << "\n=== SISTEM MANAJEMEN TURNAMEN ESPORTS (MLL) ===\n";
        cout << "1.  Tambah Turnamen (Insert Parent)\n";
        cout << "2.  Cari Turnamen (Find Parent)\n";
        cout << "3.  Tampilkan Daftar Turnamen (Print Parent)\n";
        cout << "4.  Hapus Turnamen (Delete Parent)\n";
        cout << "5.  Tambah Pertandingan ke Turnamen (Insert Child)\n";
        cout << "6.  Cari Pertandingan di Turnamen (Find Child)\n";
        cout << "7.  Tampilkan Pertandingan Turnamen (Print Child)\n";
        cout << "8.  Hapus Pertandingan dari Turnamen (Delete Child)\n";
        cout << "9.  Tampilkan Semua Data MLL (Print All)\n";
        cout << "10. Update Skor & Selesaikan Pertandingan\n";
        cout << "11. Cari Riwayat Tanding Tim Lintas Turnamen\n";
        cout << "12. Rekapitulasi Statistik Turnamen\n";
        cout << "13. Muat Data Uji Standar (3 Parent, 5 Child)\n";
        cout << "0.  Keluar\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[Error] Masukkan angka menu yang valid.\n";
            continue;
        }

        string namaTurnamen, game, idMatch, timA, timB, status, namaTim;
        long long prizePool;
        int skorA, skorB;

        switch (pilihan) {
            case 1: {
                cout << "Nama Turnamen : ";
                getline(cin >> ws, namaTurnamen);
                cout << "Nama Game     : ";
                getline(cin >> ws, game);
                cout << "Prize Pool ($): ";
                if (!(cin >> prizePool)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Prize pool harus berupa angka.\n";
                    break;
                }
                insertParent(L, createParent(namaTurnamen, game, prizePool));
                break;
            }
            case 2: {
                cout << "Masukkan Nama Turnamen yang dicari: ";
                getline(cin >> ws, namaTurnamen);
                adrParent P = findParent(L, namaTurnamen);
                if (P != nullptr) {
                    cout << "[Ditemukan] " << P->info.namaTurnamen
                         << " | Game: " << P->info.game
                         << " | Prize Pool: $" << P->info.prizePool
                         << " | Jumlah Match: " << countChild(P) << "\n";
                } else {
                    cout << "[Tidak Ditemukan] Turnamen '" << namaTurnamen << "' tidak ada.\n";
                }
                break;
            }
            case 3:
                printParent(L);
                break;
            case 4: {
                cout << "Masukkan Nama Turnamen yang akan dihapus: ";
                getline(cin >> ws, namaTurnamen);
                deleteParent(L, namaTurnamen);
                break;
            }
            case 5: {
                cout << "Masukkan Nama Turnamen tujuan: ";
                getline(cin >> ws, namaTurnamen);
                adrParent P = findParent(L, namaTurnamen);
                if (P == nullptr) {
                    cout << "[Gagal] Turnamen '" << namaTurnamen << "' tidak ditemukan.\n";
                    break;
                }
                cout << "ID Match (contoh: M01)     : ";
                getline(cin >> ws, idMatch);
                cout << "Nama Tim A                 : ";
                getline(cin >> ws, timA);
                cout << "Nama Tim B                 : ";
                getline(cin >> ws, timB);
                cout << "Skor Tim A                 : ";
                if (!(cin >> skorA)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Skor harus berupa angka.\n";
                    break;
                }
                cout << "Skor Tim B                 : ";
                if (!(cin >> skorB)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Skor harus berupa angka.\n";
                    break;
                }
                cout << "Status (Scheduled/Finished): ";
                getline(cin >> ws, status);
                insertChild(P, createChild(idMatch, timA, timB, skorA, skorB, status));
                break;
            }
            case 6: {
                cout << "Masukkan Nama Turnamen : ";
                getline(cin >> ws, namaTurnamen);
                adrParent P = findParent(L, namaTurnamen);
                if (P == nullptr) {
                    cout << "[Gagal] Turnamen tidak ditemukan.\n";
                    break;
                }
                cout << "Masukkan ID Match      : ";
                getline(cin >> ws, idMatch);
                adrChild C = findChild(P, idMatch);
                if (C != nullptr) {
                    cout << "[Ditemukan] " << C->info.idMatch << ": "
                         << C->info.timA << " (" << C->info.skorA << ") vs ("
                         << C->info.skorB << ") " << C->info.timB
                         << " [" << C->info.status << "]\n";
                } else {
                    cout << "[Tidak Ditemukan] Match '" << idMatch << "' tidak ada di turnamen ini.\n";
                }
                break;
            }
            case 7: {
                cout << "Masukkan Nama Turnamen: ";
                getline(cin >> ws, namaTurnamen);
                adrParent P = findParent(L, namaTurnamen);
                printChild(P);
                break;
            }
            case 8: {
                cout << "Masukkan Nama Turnamen : ";
                getline(cin >> ws, namaTurnamen);
                adrParent P = findParent(L, namaTurnamen);
                if (P == nullptr) {
                    cout << "[Gagal] Turnamen tidak ditemukan.\n";
                    break;
                }
                cout << "Masukkan ID Match yang dihapus: ";
                getline(cin >> ws, idMatch);
                deleteChild(P, idMatch);
                break;
            }
            case 9:
                printAll(L);
                break;
            case 10: {
                cout << "Masukkan Nama Turnamen : ";
                getline(cin >> ws, namaTurnamen);
                adrParent P = findParent(L, namaTurnamen);
                if (P == nullptr) {
                    cout << "[Gagal] Turnamen tidak ditemukan.\n";
                    break;
                }
                cout << "Masukkan ID Match      : ";
                getline(cin >> ws, idMatch);
                cout << "Skor Baru Tim A        : ";
                if (!(cin >> skorA)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Skor harus berupa angka.\n";
                    break;
                }
                cout << "Skor Baru Tim B        : ";
                if (!(cin >> skorB)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Skor harus berupa angka.\n";
                    break;
                }
                updateMatchScore(P, idMatch, skorA, skorB);
                break;
            }
            case 11: {
                cout << "Masukkan Nama Tim yang dicari: ";
                getline(cin >> ws, namaTim);
                findTeamHistory(L, namaTim);
                break;
            }
            case 12:
                rekapitulasiTurnamen(L);
                break;
            case 13:
                loadDataUji(L);
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "[Error] Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);

    return 0;
}
