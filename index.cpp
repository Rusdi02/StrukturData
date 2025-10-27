#include <iostream>
#include <iomanip>
#include <string>
#include <limits>       
#include <chrono>       
#include <thread>       

using namespace std;

#define MAX 5

struct Pasien {
    int nomor;
    string nama;
    int umur;
};

struct Queue {
    Pasien data[MAX];
    int front;
    int rear;
};

Queue q;
int next_nomor = 1;

void clearScreen() {
    cout << "\033[2J\033[1;1H"; 
}

void crossSleep(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void playBeepEffect(int duration_ms = 200) {
    cout << "...\n";
}

void cleanInput() {
    if (cin.fail()) {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInput tidak valid. Silakan masukkan angka.\n";
    } else {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void initQueue() {
    q.front = q.rear = -1;
    next_nomor = 1; 
}

bool isFull() {
    return q.rear == MAX - 1;
}

bool isEmpty() {
    return q.front == -1;
}

void inqueue(string nama, int umur) {
    if (isFull()) {
        cout << "\n>>> Antrian penuh! Tidak bisa menambah pasien.\n";
        return;
    }

    if (isEmpty()) {
        q.front = q.rear = 0;
    } else {
        q.rear++;
    }

    q.data[q.rear].nomor = next_nomor; 
    next_nomor++;
    
    q.data[q.rear].nama = nama;
    q.data[q.rear].umur = umur;

    cout << "\nPasien '" << nama << "' (" << umur << " th) masuk antrian dengan nomor: "
         << q.data[q.rear].nomor << endl;
    playBeepEffect();
    crossSleep(400);
}

void dequeue() {
    if (isEmpty()) {
        cout << "\n>>> Data queue kosong! Tidak ada antrian yang bisa dipanggil.\n"; 
        return;
    }

    Pasien keluar = q.data[q.front];
    cout << "\nMemanggil nomor antrian pertama: " << keluar.nomor
         << " - " << keluar.nama << " (" << keluar.umur << " th)" << endl; 

    playBeepEffect(500);
    cout << "Nomor antrian " << keluar.nomor << ", silakan masuk ruang periksa!" << endl;

    for (int i = q.front; i < q.rear; i++) {
        q.data[i] = q.data[i + 1];
    }
    q.rear--;

    if (q.rear < q.front) q.front = q.rear = -1;

    crossSleep(1000);
}

void listData() {
    int jumlah_pasien = (isEmpty()) ? 0 : (q.rear - q.front + 1);
    
    cout << "\nDaftar Antrian Pasien Saat Ini:\n";
    cout << "--------------------------------------------------------\n";
    cout << "Nomor Antrian Berikutnya: " << next_nomor << "\n";
    cout << "--------------------------------------------------------\n";

    if (isEmpty()) {
        cout << "Antrian pasien kosong.\n";
        cout << "--------------------------------------------------------\n";
        return;
    }
    
    cout << setw(5) << "Urut" << setw(10) << "No. Antrian" << setw(15) << "Nama Pasien" << setw(10) << "Umur" << endl;
    cout << "--------------------------------------------------------\n";
    
    int urutan = 1;
    for (int i = q.front; i <= q.rear; i++) {
        cout << setw(5) << urutan++
             << setw(10) << q.data[i].nomor
             << setw(15) << q.data[i].nama
             << setw(10) << q.data[i].umur << endl;
    }
    cout << "--------------------------------------------------------\n";
}

void specialInqueue(string nama, int umur, int posisi) {
    if (isFull()) {
        cout << "\n>>> Antrian penuh! Tidak bisa menambah pasien.\n";
        return;
    }
    
    if (posisi < 1 || posisi > q.rear + 2) {
        cout << "\n>>> Posisi tidak valid. Harus antara 1 sampai " << q.rear + 2 << ".\n";
        return;
    }
    
    int index = posisi - 1;

    if (isEmpty()) {
        q.front = q.rear = 0;
    } else {
        for (int i = q.rear; i >= index; i--) {
            q.data[i + 1] = q.data[i];
        }
        q.rear++;
    }

    q.data[index].nomor = next_nomor;
    next_nomor++;
    
    q.data[index].nama = nama;
    q.data[index].umur = umur;

    cout << "\nPasien '" << nama << "' (" << umur << " th) berhasil dimasukkan pada posisi antrian ke-" << posisi 
         << " dengan No. Antrian: " << q.data[index].nomor << endl;
    playBeepEffect();
    crossSleep(400);
}

void specialDequeue(int posisi) {
    if (isEmpty()) {
        cout << "\n>>> Antrian kosong! Tidak ada data yang bisa dikeluarkan.\n";
        return;
    }

    if (posisi < 1 || posisi > q.rear + 1) {
        cout << "\n>>> Posisi tidak valid. Harus antara 1 sampai " << q.rear + 1 << ".\n";
        return;
    }

    int index = posisi - 1;
    Pasien keluar = q.data[index];

    cout << "\nMengeluarkan pasien dengan No. Antrian: " << keluar.nomor
         << " - " << keluar.nama << " (" << keluar.umur << " th) dari urutan ke-" << posisi << endl;

    playBeepEffect();

    for (int i = index; i < q.rear; i++) {
        q.data[i] = q.data[i + 1];
    }
    q.rear--;
    
    if (q.rear < q.front) q.front = q.rear = -1;

    crossSleep(1000);
}

void loading() {
    cout << "\nMemproses";
    for (int i = 0; i < 5; i++) {
        cout << ".";
        crossSleep(300);
    }
    cout << endl;
}

int main() {
    initQueue();
    char charPilihan;
    int posisi, umur;
    string nama;

    do {
        clearScreen();
        cout << "=========================================\n";
        cout << "   REGISTRASI PASIEN POLIKNIK UDINUS   \n";
        cout << "=========================================\n";
        if (!isEmpty()) {
            cout << "\n➡️ ANTRIAN BERIKUTNYA (No. " << q.data[q.front].nomor << "): " 
                 << q.data[q.front].nama << " (" << q.data[q.front].umur << " th)\n";
        } else {
            cout << "\n✅ Antrian kosong\n";
        }
        cout << "-----------------------------------------\n";
        
        cout << "MENU:\n";
        cout << "a. Inqueue\n";
        cout << "b. Dequeue\n";
        cout << "c. List Data\n";
        cout << "d. Special Inqueue\n";
        cout << "e. Special Dequeue\n";
        cout << "f. Keluar\n";
        cout << "-------------------------------------\n";
        cout << "Pilih menu (a/b/c/d/e/f): ";

        cin >> charPilihan;
        cleanInput();

        switch (charPilihan) {
            case 'a':
                if (isFull()) {
                    cout << "\n>>> Antrian penuh! Tidak bisa menambah pasien.\n";
                } else {
                    cout << "Masukkan nama pasien: ";
                    getline(cin, nama);
                    cout << "Masukkan umur pasien: ";
                    if (!(cin >> umur)) {
                        cleanInput();
                        break;
                    }
                    cleanInput();
                    loading();
                    inqueue(nama, umur);
                }
                break;
            case 'b':
                loading();
                dequeue();
                break;
            case 'c':
                listData();
                break;
            case 'd': 
                if (isFull()) {
                    cout << "\n>>> Antrian penuh! Tidak bisa menambah pasien.\n";
                    break;
                }
                cout << "Masukkan nama pasien: ";
                getline(cin, nama);
                cout << "Masukkan umur pasien: ";
                if (!(cin >> umur)) {
                    cleanInput();
                    break;
                }
                cout << "Masukkan posisi (1 - " << q.rear + 2 << ") untuk memasukkan pasien: ";
                if (!(cin >> posisi)) {
                    cleanInput();
                    break;
                }
                cleanInput();
                loading();
                specialInqueue(nama, umur, posisi);
                break;
            case 'e':
                loading();
                cout << "Masukkan posisi (1 - " << q.rear + 1 << ") untuk mengeluarkan pasien: ";
                if (!(cin >> posisi)) {
                    cleanInput();
                    break;
                }
                cleanInput();
                specialDequeue(posisi);
                break;
            case 'f':
                cout << "\nTerima kasih telah menggunakan sistem registrasi pasien!\n";
                break;
            default:
                cout << "\nPilihan tidak valid.\n";
        }

        if (charPilihan != 'f') {
            cout << "\nTekan [ENTER] untuk lanjut...";
            cin.get(); 
        }

    } while (charPilihan != 'f');

    return 0;
}