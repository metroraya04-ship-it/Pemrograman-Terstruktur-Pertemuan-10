#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>

using namespace std;

const int MAKS = 50;

int bacaJumlah();

string bacaNama();

double bacaKomponen(string label);

void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas);

double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);

string hurufMutu(double nilai);

void cetakBaris(string nama, double nilai,
                string huruf, bool lulus);

void perbaruiPenghitung(char awal,
                        int& a, int& b, int& c,
                        int& d, int& e);

void cetakSebaran(int a, int b, int c, int d, int e);

double rerataKelas(const double nilai_akhir[], int jumlah);

int hitungLulus(const double nilai_akhir[], int jumlah);

int indeksTertinggi(const double nilai_akhir[],
                    int mulai, int jumlah);

void tukarAngka(double& a, double& b);

void tukarTeks(string& a, string& b);

void urutkanMenurun(string nama[], string npm[],
                    double nilai_akhir[], string huruf[],
                    int jumlah);

void cetakPeringkat(const string nama[], const string npm[],
                    const double nilai_akhir[], const string huruf[],
                    int jumlah);

void hitungSebaran(const string huruf[], int jumlah);

int main() {

    cout << fixed << setprecision(2);

    int jumlah_mahasiswa = bacaJumlah();

    string nama[MAKS] = {};
    string npm[MAKS] = {};
    double nilai_akhir[MAKS] = {};
    string huruf[MAKS] = {};

    cout << "SiNilai v0.8\n";

    for (int i = 0; i < jumlah_mahasiswa; i++) {

        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i + 1
             << " dari " << jumlah_mahasiswa << " ---\n";

        bacaData(nama[i], npm[i],
                 kehadiran, mingguan, uts, uas);

        nilai_akhir[i] = hitungNilaiAkhir(
            kehadiran, mingguan, uts, uas
        );

        huruf[i] = hurufMutu(nilai_akhir[i]);
    }

    urutkanMenurun(
        nama, npm, nilai_akhir, huruf,
        jumlah_mahasiswa
    );

    cetakPeringkat(
        nama, npm, nilai_akhir, huruf,
        jumlah_mahasiswa
    );

    double rata_rata = rerataKelas(
        nilai_akhir, jumlah_mahasiswa
    );

    int jumlah_lulus = hitungLulus(
        nilai_akhir, jumlah_mahasiswa
    );

    int tertinggi = indeksTertinggi(
        nilai_akhir, 0, jumlah_mahasiswa
    );

    cout << "         Laporan Kelas\n";
    cout << left << setw(19) << "Jumlah mahasiswa"
         << ": " << jumlah_mahasiswa << '\n';

    cout << left << setw(19) << "Lulus"
         << ": " << jumlah_lulus << '\n';

    cout << left << setw(19) << "Belum lulus"
         << ": " << jumlah_mahasiswa - jumlah_lulus << '\n';

    cout << left << setw(19) << "Rata-rata kelas"
         << ": " << rata_rata << '\n';

    cout << left << setw(19) << "Nilai tertinggi"
         << ": " << nama[tertinggi]
         << " (" << nilai_akhir[tertinggi] << ")\n";

    cout << "\nSebaran Huruf Mutu:\n";

    hitungSebaran(huruf, jumlah_mahasiswa);

    cout << "\nProgram Selesai\n";

    return 0;
}

int bacaJumlah() {

    int jumlah = 0;

    cout << "Jumlah mahasiswa (1 sampai 50): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {

        if (cin.fail()) {

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Itu bukan angka. ";
        }
        else {

            cin.ignore(1000, '\n');

            cout << "Jumlah harus 1 sampai 50. ";
        }

        cout << "Coba lagi: ";
        cin >> jumlah;
    }

    cin.ignore(1000, '\n');

    return jumlah;
}


string bacaNama() {

    string nama;

    bool sah = false;

    do {

        cout << "Nama      : ";
        getline(cin, nama);

        bool ada_huruf = false;
        bool ada_angka = false;

        for (int i = 0; i < nama.length(); i++) {

            if (nama[i] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(static_cast<unsigned char>(nama[i]))) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        }
        else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        }
        else {
            sah = true;
        }

    } while (!sah);

    bool awal_kata = true;

    for (int i = 0; i < nama.length(); i++) {

        if (nama[i] == ' ') {
            awal_kata = true;
        }
        else if (awal_kata) {

            nama[i] = static_cast<char>(
                toupper(static_cast<unsigned char>(nama[i]))
            );

            awal_kata = false;
        }
        else {

            nama[i] = static_cast<char>(
                tolower(static_cast<unsigned char>(nama[i]))
            );
        }
    }

    return nama;
}


double bacaKomponen(string label) {

    double nilai = 0;

    cout << label << " (0-100): ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {

        if (cin.fail()) {

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Itu bukan angka. ";
        }
        else {

            cin.ignore(1000, '\n');

            cout << "Harus angka 0 sampai 100. ";
        }

        cout << "Coba lagi: ";
        cin >> nilai;
    }

    return nilai;
}


void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas) {

    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran");

    mingguan = bacaKomponen("Mingguan ");

    uts = bacaKomponen("UTS      ");

    uas = bacaKomponen("UAS      ");

    cin.ignore(1000, '\n');
}


double hitungNilaiAkhir(double kehadiran,
                        double mingguan,
                        double uts,
                        double uas) {

    double hasil =
        kehadiran * 0.10 +
        mingguan * 0.45 +
        uts * 0.25 +
        uas * 0.20;

    return hasil;
}

string hurufMutu(double nilai) {

    if (nilai >= 85) {
        return "A";
    }
    else if (nilai >= 80) {
        return "B+";
    }
    else if (nilai >= 70) {
        return "B";
    }
    else if (nilai >= 60) {
        return "C";
    }
    else if (nilai >= 50) {
        return "D";
    }
    else {
        return "E";
    }
}

void cetakBaris(string nama, double nilai,
                string huruf, bool lulus) {

    cout << "\nHasil Mahasiswa:\n";

    cout << left << setw(20) << "Nama"
         << ": " << nama << '\n';

    cout << left << setw(20) << "Nilai Akhir"
         << ": " << nilai << '\n';

    cout << left << setw(20) << "Huruf Mutu"
         << ": " << huruf << '\n';

    cout << left << setw(20) << "Status"
         << ": " << (lulus ? "Lulus" : "Belum lulus")
         << '\n';
}

void perbaruiPenghitung(char awal,
                        int& a, int& b, int& c,
                        int& d, int& e) {

    switch (awal) {

        case 'A':
            a++;
            break;

        case 'B':
            b++;
            break;

        case 'C':
            c++;
            break;

        case 'D':
            d++;
            break;

        case 'E':
            e++;
            break;
    }
}


void cetakSebaran(int a, int b, int c, int d, int e) {

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {

        int jumlah = 0;

        if (huruf == 'A') {
            jumlah = a;
        }
        else if (huruf == 'B') {
            jumlah = b;
        }
        else if (huruf == 'C') {
            jumlah = c;
        }
        else if (huruf == 'D') {
            jumlah = d;
        }
        else if (huruf == 'E') {
            jumlah = e;
        }

        cout << huruf << " | ";

        for (int j = 0; j < jumlah; j++) {
            cout << "#";
        }

        cout << " " << jumlah << '\n';
    }
}

double rerataKelas(const double nilai_akhir[], int jumlah) {

    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += nilai_akhir[i];
    }

    return total / jumlah;
}

int hitungLulus(const double nilai_akhir[], int jumlah) {

    int lulus = 0;

    for (int i = 0; i < jumlah; i++) {

        if (nilai_akhir[i] >= 60) {
            lulus++;
        }
    }

    return lulus;
}

int indeksTertinggi(const double nilai_akhir[],
                    int mulai, int jumlah) {

    int tertinggi = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {

        if (nilai_akhir[i] > nilai_akhir[tertinggi]) {
            tertinggi = i;
        }
    }

    return tertinggi;
}

void tukarAngka(double& a, double& b) {

    double sementara = a;

    a = b;
    b = sementara;
}

void tukarTeks(string& a, string& b) {

    string sementara = a;

    a = b;
    b = sementara;
}

void urutkanMenurun(string nama[], string npm[],
                    double nilai_akhir[], string huruf[],
                    int jumlah) {

    for (int i = 0; i < jumlah - 1; i++) {

        int tertinggi = indeksTertinggi(
            nilai_akhir, i, jumlah
        );

        if (tertinggi != i) {

            tukarAngka(
                nilai_akhir[i],
                nilai_akhir[tertinggi]
            );

            tukarTeks(
                nama[i],
                nama[tertinggi]
            );

            tukarTeks(
                npm[i],
                npm[tertinggi]
            );

            tukarTeks(
                huruf[i],
                huruf[tertinggi]
            );
        }
    }
}

void cetakPeringkat(const string nama[], const string npm[],
                    const double nilai_akhir[], const string huruf[],
                    int jumlah) {

    cout << "\n=== Peringkat Kelas ===\n";

    for (int i = 0; i < jumlah; i++) {

        cout << right << setw(2) << i + 1 << ". ";

        cout << left << setw(12) << npm[i];

        cout << left << setw(24) << nama[i];

        cout << right << setw(6) << nilai_akhir[i];

        cout << "   " << huruf[i] << '\n';
    }
}

void hitungSebaran(const string huruf[], int jumlah) {

    int jumlah_A = 0;
    int jumlah_B = 0;
    int jumlah_C = 0;
    int jumlah_D = 0;
    int jumlah_E = 0;

    for (int i = 0; i < jumlah; i++) {

        perbaruiPenghitung(
            huruf[i][0],
            jumlah_A,
            jumlah_B,
            jumlah_C,
            jumlah_D,
            jumlah_E
        );
    }

    cetakSebaran(
        jumlah_A,
        jumlah_B,
        jumlah_C,
        jumlah_D,
        jumlah_E
    );
}