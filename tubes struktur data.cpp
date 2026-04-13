#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;

struct Tiket {
    int id;
    string namaEvent;
    string namaPembeli;
    int jumlah;
    int harga;
};

class ManajemenTiket {
private:
    Tiket *data;
    int kapasitas, jumlahData;

    string daftarEvent[5] = {"Konser Musik", "Seminar IT", "Festival Kuliner", "Pameran Seni", "Workshop Coding"};
    int hargaEvent[5] = {100000, 75000, 50000, 60000, 120000};
    int stokEvent[5] = {50, 40, 60, 30, 25};

    void resize() {
        kapasitas *= 2;
        Tiket *baru = new Tiket[kapasitas];
        for (int i = 0; i < jumlahData; i++) baru[i] = data[i];
        delete[] data;
        data = baru;
    }

    int inputInt(string pesan) {
        int x;
        while (true) {
            cout << pesan;
            cin >> x;
            if (cin.fail()) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Input harus angka!\n";
            } else return x;
        }
    }

    string inputString(string pesan) {
        string hasil;
        cout << pesan;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, hasil);
        return hasil;
    }

public:
    ManajemenTiket() {
        kapasitas = 5;
        jumlahData = 0;
        data = new Tiket[kapasitas];
    }

    ~ManajemenTiket() { delete[] data; }

    void tampilDaftarEvent() {
        cout << "\n=== DAFTAR EVENT ===\n";
        for (int i = 0; i < 5; i++) {
            cout << i+1 << ". " << daftarEvent[i]
                 << " | Harga: " << hargaEvent[i]
                 << " | Stok: " << stokEvent[i] << endl;
        }
    }

    void tambahData() {
        if (jumlahData == kapasitas) resize();
        cout << "\n=== Tambah Data ===\n";

        data[jumlahData].id = inputInt("ID: ");

        tampilDaftarEvent();
        int pilihEvent = inputInt("Pilih Event (1-5): ");

        if (pilihEvent < 1 || pilihEvent > 5) {
            cout << "Pilihan tidak valid!\n";
            return;
        }

        int jumlah = inputInt("Jumlah Tiket: ");

        if (jumlah > stokEvent[pilihEvent - 1]) {
            cout << "Stok tidak mencukupi!\n";
            return;
        }

        data[jumlahData].namaEvent = daftarEvent[pilihEvent - 1];
        data[jumlahData].harga = hargaEvent[pilihEvent - 1];

        data[jumlahData].namaPembeli = inputString("Nama Pembeli: ");
        data[jumlahData].jumlah = jumlah;

        stokEvent[pilihEvent - 1] -= jumlah;

        jumlahData++;
        cout << "Berhasil!\n";
    }

    void tampilData() {
        cout << "\n=== DATA TIKET ===\n";
        cout << left << setw(5) << "ID" << setw(20) << "Event" << setw(15)
             << "Pembeli" << setw(10) << "Jumlah" << setw(10)
             << "Harga" << setw(10) << "Total" << endl;
        for (int i = 0; i < jumlahData; i++) {
            cout << setw(5) << data[i].id
                 << setw(20) << data[i].namaEvent
                 << setw(15) << data[i].namaPembeli
                 << setw(10) << data[i].jumlah
                 << setw(10) << data[i].harga
                 << setw(10) << data[i].jumlah * data[i].harga << endl;
        }
    }

    void hapusData() {
        int id = inputInt("ID hapus: ");
        for (int i = 0; i < jumlahData; i++) {
            if (data[i].id == id) {
                for (int j = i; j < jumlahData - 1; j++) data[j] = data[j + 1];
                jumlahData--;
                cout << "Terhapus!\n";
                return;
            }
        }
        cout << "Tidak ditemukan\n";
    }

    void updateData() {
        int id = inputInt("ID update: ");
        for (int i = 0; i < jumlahData; i++) {
            if (data[i].id == id) {
                tampilDaftarEvent();
                int pilihEvent = inputInt("Pilih Event baru (1-5): ");

                if (pilihEvent >= 1 && pilihEvent <= 5) {
                    data[i].namaEvent = daftarEvent[pilihEvent - 1];
                    data[i].harga = hargaEvent[pilihEvent - 1];
                }

                data[i].namaPembeli = inputString("Pembeli baru: ");
                data[i].jumlah = inputInt("Jumlah: ");
                cout << "Updated!\n";
                return;
            }
        }
        cout << "Tidak ditemukan\n";
    }

    // SORTING (Bubble Sort berdasarkan ID)
    void sortData() {
        for (int i = 0; i < jumlahData - 1; i++) {
            for (int j = 0; j < jumlahData - i - 1; j++) {
                if (data[j].id > data[j + 1].id) {
                    Tiket temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
        cout << "Data berhasil diurutkan berdasarkan ID!\n";
    }

    void statistik() {
        if (jumlahData == 0) return;
        int maxTiket = 0, idxEvent = 0;
        for (int i = 0; i < jumlahData; i++) {
            if (data[i].jumlah > maxTiket) {
                maxTiket = data[i].jumlah;
                idxEvent = i;
            }
        }
        cout << "\nEvent Terlaris: " << data[idxEvent].namaEvent << endl;
    }

    void simpanFile() {
        ofstream f("data.txt");
        for (int i = 0; i < jumlahData; i++)
            f << data[i].id << " " << data[i].namaEvent << " "
              << data[i].namaPembeli << " " << data[i].jumlah << " "
              << data[i].harga << endl;
        f.close();
        cout << "Data disimpan ke file!\n";
    }
};

bool login() {
    string user, pass;
    cout << "\n=== LOGIN ADMIN ===\n";
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    return (user == "admin" && pass == "123");
}

int main() {
    if (!login()) {
        cout << "Login gagal!\n";
        return 0;
    }

    ManajemenTiket mt;
    int pilih;

    do {
        cout << "\n=== MENU ===\n";
        cout << "1.Tambah 2.Tampil 3.Hapus 4.Update 5.Sort 6.Statistik 7.Simpan 0.Keluar\n";
        cout << "Pilih: "; cin >> pilih;

        switch (pilih) {
            case 1: mt.tambahData(); break;
            case 2: mt.tampilData(); break;
            case 3: mt.hapusData(); break;
            case 4: mt.updateData(); break;
            case 5: mt.sortData(); break;
            case 6: mt.statistik(); break;
            case 7: mt.simpanFile(); break;
        }
    } while (pilih != 0);

    return 0;
}