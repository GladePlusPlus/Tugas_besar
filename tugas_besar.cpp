#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// ==========================================
// 1. DEKLARASI TYPEDEF STRUCT
// ==========================================
typedef struct {
    string nama;
    int kodeJabatan;
    string namaJabatan;
    long long gajiPokok;
    long long rateLembur;
    int jamLembur;
    int hariAbsen;
    long long upahLembur;
    long long tunjanganKehadiran;
    long long potonganAbsen;
    long long penghasilanBruto;
    long long pajak;
    long long gajiBersih;
} Karyawan;

// ==========================================
// 2. KUMPULAN FUNGSI (MENGEMBALIKAN NILAI)
// ==========================================

// Fungsi mengubah string ke huruf kecil (untuk validasi duplikat & sorting A-Z)
string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// Fungsi memformat angka menjadi format Rupiah dengan titik (contoh: 7.432.000)
string formatRupiah(long long nominal) {
    bool negatif = false;
    if (nominal < 0) {
        negatif = true;
        nominal = -nominal;
    }
    string str = to_string(nominal);
    int n = str.length() - 3;
    while (n > 0) {
        str.insert(n, ".");
        n -= 3;
    }
    if (negatif) str = "-" + str;
    return "Rp" + str;
}

// Fungsi validasi login sesuai ketentuan soal
bool validasiLogin() {
    string username, password;
    cout << "=== LOGIN SISTEM PENGGAJIAN KARYAWAN ===" << endl;
    cout << "Username: ";
    getline(cin, username);
    cout << "Password: ";
    getline(cin, password);

    if (username == "gajiani" && password == "konveksiani") {
        return true;
    }
    return false;
}

// Fungsi mengecek apakah nama karyawan sudah pernah diinput
bool cekNamaDuplikat(const vector<Karyawan>& daftar, string nama) {
    string target = toLowerStr(nama);
    for (size_t i = 0; i < daftar.size(); i++) {
        if (toLowerStr(daftar[i].nama) == target) {
            return true;
        }
    }
    return false;
}

// Fungsi mendapatkan nama jabatan berdasarkan kode (1-3)
string getNamaJabatan(int kode) {
    if (kode == 1) return "Staf";
    if (kode == 2) return "Supervisor";
    return "Manajer";
}

// Fungsi mendapatkan gaji pokok berdasarkan kode jabatan
long long getGajiPokok(int kode) {
    if (kode == 1) return 4500000;
    if (kode == 2) return 6500000;
    return 9000000;
}

// Fungsi mendapatkan upah lembur per jam berdasarkan kode jabatan
long long getRateLembur(int kode) {
    if (kode == 1) return 30000;
    if (kode == 2) return 40000;
    return 55000;
}

// Fungsi menghitung upah lembur bertingkat (jam 1-2 = 1.5x, jam ke-3 dst = 2x)
long long hitungUpahLembur(int jamLembur, long long rateLembur) {
    if (jamLembur <= 0) return 0;
    if (jamLembur <= 2) {
        return jamLembur * (rateLembur * 3 / 2);
    }
    long long lemburAwal = 2 * (rateLembur * 3 / 2);
    long long lemburSisa = (jamLembur - 2) * (rateLembur * 2);
    return lemburAwal + lemburSisa;
}

// Fungsi menghitung pajak penghasilan progresif per lapisan
long long hitungPajak(long long bruto) {
    if (bruto <= 5000000) {
        return 0;
    } else if (bruto <= 10000000) {
        return (bruto - 5000000) * 5 / 100;
    } else {
        long long pajakLapis1 = 5000000 * 5 / 100; // 5% dari 5.000.000 = 250.000
        long long pajakLapis2 = (bruto - 10000000) * 10 / 100;
        return pajakLapis1 + pajakLapis2;
    }
}

// Fungsi pembanding untuk pengurutan peringkat karyawan
bool bandingkanKaryawan(const Karyawan& a, const Karyawan& b) {
    // 1. Gaji bersih terbesar
    if (a.gajiBersih != b.gajiBersih) {
        return a.gajiBersih > b.gajiBersih;
    }
    // 2. Jika sama, jam lembur terbanyak
    if (a.jamLembur != b.jamLembur) {
        return a.jamLembur > b.jamLembur;
    }
    // 3. Jika masih sama, nama A-Z
    return toLowerStr(a.nama) < toLowerStr(b.nama);
}

// ==========================================
// 3. KUMPULAN PROSEDUR (VOID)
// ==========================================

// Prosedur menghitung seluruh rincian gaji dan menyimpannya ke struct Karyawan
void hitungRincianGaji(Karyawan& k) {
    k.namaJabatan = getNamaJabatan(k.kodeJabatan);
    k.gajiPokok = getGajiPokok(k.kodeJabatan);
    k.rateLembur = getRateLembur(k.kodeJabatan);

    k.upahLembur = hitungUpahLembur(k.jamLembur, k.rateLembur);
    k.tunjanganKehadiran = (k.hariAbsen == 0) ? 300000 : 0;
    k.potonganAbsen = (long long)k.hariAbsen * 150000;

    k.penghasilanBruto = k.gajiPokok + k.upahLembur + k.tunjanganKehadiran - k.potonganAbsen;
    k.pajak = hitungPajak(k.penghasilanBruto);
    k.gajiBersih = k.penghasilanBruto - k.pajak;
}

// Prosedur menginput data satu karyawan beserta validasinya
void inputSatuKaryawan(vector<Karyawan>& daftar) {
    Karyawan k;

    // Validasi nama (tidak boleh kosong & tidak boleh duplikat)
    while (true) {
        cout << "Nama karyawan              : ";
        getline(cin, k.nama);

        if (k.nama.empty()) {
            cout << "Nama tidak boleh kosong!" << endl;
        } else if (cekNamaDuplikat(daftar, k.nama)) {
            cout << "Karyawan sudah diinput" << endl;
        } else {
            break;
        }
    }

    // Validasi kode jabatan (1-3)
    while (true) {
        cout << "Jabatan (1:Staf, 2:Supervisor, 3:Manajer): ";
        if (cin >> k.kodeJabatan && k.kodeJabatan >= 1 && k.kodeJabatan <= 3) {
            break;
        }
        cout << "Kode jabatan harus 1-3!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    // Validasi jam lembur (0-40)
    while (true) {
        cout << "Jam lembur (0-40)          : ";
        if (cin >> k.jamLembur && k.jamLembur >= 0 && k.jamLembur <= 40) {
            break;
        }
        cout << "Jam lembur harus antara 0 sampai 40!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    // Validasi jumlah hari absen (0-26)
    while (true) {
        cout << "Jumlah hari absen (0-26)   : ";
        if (cin >> k.hariAbsen && k.hariAbsen >= 0 && k.hariAbsen <= 26) {
            break;
        }
        cout << "Jumlah hari absen harus antara 0 sampai 26!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n'); // Bersihkan buffer newline

    // Panggil prosedur perhitungan gaji
    hitungRincianGaji(k);

    // Simpan ke daftar
    daftar.push_back(k);
    cout << "Data berhasil disimpan" << endl;
}

// Prosedur mengurutkan peringkat karyawan
void urutkanPeringkat(vector<Karyawan>& daftar) {
    sort(daftar.begin(), daftar.end(), bandingkanKaryawan);
}

// Prosedur menampilkan hasil ke layar dan mencetaknya ke file .txt
void tampilDanCetakLaporan(const vector<Karyawan>& daftar, string bulan) {
    long long totalGajiBersih = 0;
    long long totalPajak = 0;
    long long totalUpahLembur = 0;

    for (size_t i = 0; i < daftar.size(); i++) {
        totalGajiBersih += daftar[i].gajiBersih;
        totalPajak += daftar[i].pajak;
        totalUpahLembur += daftar[i].upahLembur;
    }

    // Nama file output .txt
    string namaFile = "laporan_gaji_" + bulan + ".txt";
    for (size_t i = 0; i < namaFile.length(); i++) {
        if (namaFile[i] == ' ') namaFile[i] = '_';
    }

    ofstream fileOut(namaFile.c_str());

    // Susun output agar identik antara konsol dan file .txt
    cout << "\n==========================================" << endl;
    cout << "Karyawan dengan gaji bersih terbesar adalah " << daftar[0].nama
         << " (" << daftar[0].namaJabatan << ") sebesar " << formatRupiah(daftar[0].gajiBersih) << endl;
    cout << "Total keseluruhan gaji bersih yang dibayarkan bulan " << bulan
         << " adalah sebesar " << formatRupiah(totalGajiBersih) << endl;
    cout << "Total keseluruhan pajak penghasilan bulan " << bulan
         << " adalah sebesar " << formatRupiah(totalPajak) << endl;
    cout << "Total keseluruhan upah lembur bulan " << bulan
         << " adalah sebesar " << formatRupiah(totalUpahLembur) << endl;
    cout << "Urutan peringkat gaji:" << endl;

    if (fileOut.is_open()) {
        fileOut << "Karyawan dengan gaji bersih terbesar adalah " << daftar[0].nama
                << " (" << daftar[0].namaJabatan << ") sebesar " << formatRupiah(daftar[0].gajiBersih) << endl;
        fileOut << "Total keseluruhan gaji bersih yang dibayarkan bulan " << bulan
                << " adalah sebesar " << formatRupiah(totalGajiBersih) << endl;
        fileOut << "Total keseluruhan pajak penghasilan bulan " << bulan
                << " adalah sebesar " << formatRupiah(totalPajak) << endl;
        fileOut << "Total keseluruhan upah lembur bulan " << bulan
                << " adalah sebesar " << formatRupiah(totalUpahLembur) << endl;
        fileOut << "Urutan peringkat gaji:" << endl;
    }

    for (size_t i = 0; i < daftar.size(); i++) {
        string baris = to_string(i + 1) + ". " + daftar[i].nama + " | " +
                       daftar[i].namaJabatan + " | " + formatRupiah(daftar[i].gajiBersih);
        cout << baris << endl;
        if (fileOut.is_open()) {
            fileOut << baris << endl;
        }
    }

    if (fileOut.is_open()) {
        fileOut.close();
        cout << "\nLuaran berhasil dicetak ke file: " << namaFile << endl;
    }
}

// ==========================================
// 4. PROGRAM UTAMA (MAIN)
// ==========================================
int main() {
    // Validasi login
    if (!validasiLogin()) {
        cout << "Username atau password salah. Program berhenti." << endl;
        return 0;
    }

    string bulan;
    cout << "\nInput bulan penggajian: ";
    getline(cin, bulan);

    vector<Karyawan> daftarKaryawan;
    string pilihan;

    while (true) {
        cout << "\nApakah anda ingin menginputkan data karyawan? (iya/tidak): ";
        getline(cin, pilihan);
        string p = toLowerStr(pilihan);

        if (p == "iya" || p == "y" || p == "ya") {
            inputSatuKaryawan(daftarKaryawan);
        } else if (p == "tidak" || p == "t" || p == "no") {
            break;
        } else {
            cout << "Pilihan tidak valid. Ketik 'iya' atau 'tidak'." << endl;
        }
    }

    // Jika tidak ada data yang diinput, program langsung berhenti
    if (daftarKaryawan.empty()) {
        cout << "Tidak ada data karyawan yang diinput. Program berhenti." << endl;
        return 0;
    }

    // Proses pengurutan dan output
    urutkanPeringkat(daftarKaryawan);
    tampilDanCetakLaporan(daftarKaryawan, bulan);

    return 0;
}
