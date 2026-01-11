#include <iostream>
using namespace std;

/* ================== TYPEDEF ================== */
typedef struct elemenUser* adrUser;
typedef struct elemenWorkout* adrWorkout;

/* ================== STRUCT INFO ================== */
struct User {
    string name;
    string uid;
};

struct Workout {
    string nama;
    int durasi;
    int kalori;
    string tanggal;
};

/* ================== STRUCT NODE ================== */
struct elemenUser {
    User info;
    adrUser next;
    adrUser prev;
    adrWorkout firstWorkout;
};

struct elemenWorkout {
    Workout info;
    adrWorkout next;
    adrWorkout prev;
};

/* ================== LIST ================== */
struct ListUser {
    adrUser first;
    adrUser last;
};

/* ================== FUNGSI ================== */
void createListUser(ListUser &L) {
    L.first = NULL;
    L.last  = NULL;
}

bool isEmptyUser(ListUser L) {
    return (L.first == NULL);
}

bool isEmptyWorkout(adrUser p) {
    return (p->firstWorkout == NULL);
}

adrUser createElemenUser(string name, string uid) {
    adrUser p = new elemenUser;
    p->info.name = name;
    p->info.uid  = uid;
    p->next = NULL;
    p->prev = NULL;
    p->firstWorkout = NULL;
    return p;
}

adrWorkout createElemenWorkout(string nama, int durasi, int kalori, string tanggal) {
    adrWorkout p = new elemenWorkout;
    p->info.nama = nama;
    p->info.durasi = durasi;
    p->info.kalori = kalori;
    p->info.tanggal = tanggal;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

/* ================== ADD ================== */
void addUser(ListUser &L, adrUser p) {
    if (isEmptyUser(L)) {
        L.first = p;
        L.last  = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

void addWorkout(adrUser p, adrWorkout q) {
    if (isEmptyWorkout(p)) {
        p->firstWorkout = q;
    } else {
        adrWorkout temp = p->firstWorkout;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = q;
        q->prev = temp;
    }
}

/* ================== SEARCH ================== */
adrUser searchUser(ListUser L, string uid) {
    adrUser p = L.first;
    while (p != NULL) {
        if (p->info.uid == uid)
            return p;
        p = p->next;
    }
    return NULL;
}

void searchWorkoutPerUser(ListUser L) {
    if (L.first == NULL) {
        cout << "Belum ada user!\n";
        return;
    }

    string uid, namaCari;
    cout << "Masukkan ID User      : ";
    cin >> uid;

    adrUser u = searchUser(L, uid);
    if (u == NULL) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    if (u->firstWorkout == NULL) {
        cout << "User ini belum memiliki workout.\n";
        return;
    }

    cout << "Masukkan nama workout : ";
    cin.ignore();
    getline(cin, namaCari);

    adrWorkout w = u->firstWorkout;
    bool ketemu = false;

    while (w != NULL) {
        if (w->info.nama == namaCari) {
            ketemu = true;
            cout << "\n=== WORKOUT DITEMUKAN ===\n";
            cout << "User   : " << u->info.name << endl;
            cout << "Workout: " << w->info.nama << endl;
            cout << "Durasi : " << w->info.durasi << " menit\n";
            cout << "Kalori : " << w->info.kalori << endl;
            cout << "Tanggal: " << w->info.tanggal << endl;
            break;
        }
        w = w->next;
    }

    if (!ketemu) {
        cout << "Workout tidak ditemukan pada user ini.\n";
    }
}

/* ================== DISPLAY ================== */
void displayList(ListUser L) {
    if (L.first == NULL) {
        cout << "Belum ada data user.\n";
        return;
    }

    adrUser u = L.first;

    while (u != NULL) {
        cout << "\n===========================================================\n";
        cout << "User : " << u->info.name << " (" << u->info.uid << ")\n";
        cout << "-----------------------------------------------------------\n";
        cout << "| No | Workout        | Durasi | Kalori | Tanggal        |\n";
        cout << "-----------------------------------------------------------\n";

        adrWorkout w = u->firstWorkout;
        int no = 1;

        if (w == NULL) {
            cout << "| -- | -              | -      | -      | -              |\n";
        }

        while (w != NULL) {
            cout << "| " << no++;

            cout << "  | " << w->info.nama;
            cout << string(15 - w->info.nama.length(), ' ');

            cout << "| " << w->info.durasi;
            cout << string(7 - to_string(w->info.durasi).length(), ' ');

            cout << "| " << w->info.kalori;
            cout << string(7 - to_string(w->info.kalori).length(), ' ');

            cout << "| " << w->info.tanggal;
            cout << string(14 - w->info.tanggal.length(), ' ');

            cout << "|\n";

            w = w->next;
        }

        cout << "-----------------------------------------------------------\n";
        u = u->next;
    }
}

void sortWorkoutAsc(ListUser L) {
    string uid;
    cout << "Masukkan ID User: ";
    cin >> uid;

    adrUser u = searchUser(L, uid);
    if (u == NULL) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    if (u->firstWorkout == NULL || u->firstWorkout->next == NULL) {
        cout << "Workout belum cukup untuk diurutkan.\n";
        return;
    }

    for (adrWorkout i = u->firstWorkout; i != NULL; i = i->next) {
        adrWorkout min = i;

        for (adrWorkout j = i->next; j != NULL; j = j->next) {
            if (j->info.durasi < min->info.durasi) {
                min = j;
            }
        }

        if (min != i) {
            swap(i->info.nama, min->info.nama);
            swap(i->info.durasi, min->info.durasi);
            swap(i->info.kalori, min->info.kalori);
            swap(i->info.tanggal, min->info.tanggal);
        }
    }

    cout << "Workout berhasil diurutkan ASCENDING berdasarkan durasi.\n";
}

void sortWorkoutDesc(ListUser L) {
    string uid;
    cout << "Masukkan ID User: ";
    cin >> uid;

    adrUser u = searchUser(L, uid);
    if (u == NULL) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    if (u->firstWorkout == NULL || u->firstWorkout->next == NULL) {
        cout << "Workout belum cukup untuk diurutkan.\n";
        return;
    }

    for (adrWorkout i = u->firstWorkout; i != NULL; i = i->next) {
        adrWorkout max = i;

        for (adrWorkout j = i->next; j != NULL; j = j->next) {
            if (j->info.durasi > max->info.durasi) {
                max = j;
            }
        }

        if (max != i) {
            swap(i->info.nama, max->info.nama);
            swap(i->info.durasi, max->info.durasi);
            swap(i->info.kalori, max->info.kalori);
            swap(i->info.tanggal, max->info.tanggal);
        }
    }

    cout << "Workout berhasil diurutkan DESCENDING berdasarkan durasi.\n";
}

void laporanTotalKaloriPerUser(ListUser L) {
    if (L.first == NULL) {
        cout << "Belum ada user!\n";
        return;
    }

    string uid;
    cout << "Masukkan ID User: ";
    cin >> uid;

    adrUser u = searchUser(L, uid);
    if (u == NULL) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    if (u->firstWorkout == NULL) {
        cout << "User belum memiliki workout.\n";
        return;
    }

    int total = 0;
    adrWorkout w = u->firstWorkout;

    while (w != NULL) {
        total += w->info.kalori;
        w = w->next;
    }

    cout << "\n===== LAPORAN TOTAL KALORI =====\n";
    cout << "User  : " << u->info.name << endl;
    cout << "ID    : " << u->info.uid << endl;
    cout << "Total Kalori Terbakar: " << total << " kalori\n";
    cout << "================================\n";
}

void rekomendasiWorkout(ListUser L) {
    if (L.first == NULL) {
        cout << "Belum ada user!\n";
        return;
    }

    string uid;
    cout << "Masukkan ID User: ";
    cin >> uid;

    adrUser u = searchUser(L, uid);
    if (u == NULL) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    if (u->firstWorkout == NULL) {
        cout << "\nUser belum memiliki workout.\n";
        cout << "Rekomendasi: Mulai dengan Stretching dan Walking.\n";
        return;
    }

    int totalKalori = 0;
    int jumlahWorkout = 0;

    adrWorkout w = u->firstWorkout;
    while (w != NULL) {
        totalKalori += w->info.kalori;
        jumlahWorkout++;
        w = w->next;
    }

    cout << "\n===== REKOMENDASI WORKOUT =====\n";
    cout << "User           : " << u->info.name << endl;
    cout << "Jumlah Workout : " << jumlahWorkout << endl;
    cout << "Total Kalori   : " << totalKalori << " kalori\n";

    cout << "Rekomendasi    : ";

    if (totalKalori < 300) {
        cout << "Stretching, Walking\n";
    }
    else if (totalKalori <= 700) {
        cout << "Jogging, Cycling\n";
    }
    else {
        cout << "HIIT, Strength Training\n";
    }

    cout << "==============================\n";
}

/* ================== MAIN ================== */
int main() {
    ListUser L;
    createListUser(L);

    int pilih;
    string uid, namaUser;

    do {
        cout << "\n=== MENU APLIKASI WORKOUT (MLL) ===\n";
        cout << "1. Tambah User\n";
        cout << "2. Tambah Workout ke User\n";
        cout << "3. Tampilkan Semua Data\n";
        cout << "4. Cari Workout per User\n";
        cout << "5. Urutkan Workout Ascending (Durasi)\n";
        cout << "6. Urutkan Workout Descending (Durasi)\n";
        cout << "7. Laporan Total Kalori per User\n";
        cout << "8. Rekomendasi Workout\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan ID User   : ";
            cin >> uid;
            cout << "Masukkan Nama User : ";
            cin.ignore();
            getline(cin, namaUser);

            addUser(L, createElemenUser(namaUser, uid));
            cout << "User berhasil ditambahkan.\n";
        }

        else if (pilih == 2) {
            cout << "Masukkan ID User: ";
            cin >> uid;

            adrUser u = searchUser(L, uid);
            if (u == NULL) {
                cout << "User tidak ditemukan!\n";
            } else {
                string namaWorkout, tanggal;
                int durasi, kalori;

                cout << "Nama Workout : ";
                cin.ignore();
                getline(cin, namaWorkout);
                cout << "Durasi (menit): ";
                cin >> durasi;
                cout << "Kalori       : ";
                cin >> kalori;
                cout << "Tanggal      : ";
                cin.ignore();
                getline(cin, tanggal);

                addWorkout(u, createElemenWorkout(namaWorkout, durasi, kalori, tanggal));
                cout << "Workout berhasil ditambahkan.\n";
            }
        }

        else if (pilih == 3) {
            displayList(L);
        }

        else if (pilih == 4) {
            searchWorkoutPerUser(L);
        }

        else if (pilih == 5) {
            sortWorkoutAsc(L);
        }
        else if (pilih == 6) {
            sortWorkoutDesc(L);
        }

        else if (pilih == 7) {
            laporanTotalKaloriPerUser(L);
        }

        else if (pilih == 8) {
            rekomendasiWorkout(L);
        }

        else if (pilih == 0) {
            cout << "Program selesai.\n";
        }

        else {
            cout << "Pilihan tidak valid!\n";
        }

    } while (pilih != 0);

    return 0;
}