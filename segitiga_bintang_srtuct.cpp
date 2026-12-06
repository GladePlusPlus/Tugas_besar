#include <iostream>
using namespace std;

// ===== STRUCT =====
struct Segitiga {
    int n;
    char x;
};

// ===== PROSEDUR: input data =====
void inputData(Segitiga &s) {
    cout << "Masukkan jumlah baris: ";
    cin >> s.n;
    cout << "Masukkan karakter: ";
    cin >> s.x;
}

// ===== PROSEDUR: cetak spasi =====
void cetakSpasi(int jumlah) {
    for (int s = 1; s <= jumlah; s++) {
        cout << " ";
    }
}

// ===== PROSEDUR: cetak karakter per baris =====
void cetakKarakter(char x, int i) {
    for (int j = 1; j <= i; j++) {
        cout << x;
        if (j < i) {
            cout << " ";
        }
    }
}

// ===== PROSEDUR: cetak segitiga =====
void cetakSegitiga(Segitiga s) {
    for (int i = 1; i <= s.n; i++) {
        cetakSpasi(s.n - i);   // panggil prosedur spasi
        cetakKarakter(s.x, i); // panggil prosedur karakter
        cout << endl;
    }
}

// ===== FUNGSI: hitung total karakter yang dicetak =====
int hitungTotalKarakter(int n) {
    // jumlah karakter = 1 + 2 + ... + n = n*(n+1)/2
    return n * (n + 1) / 2;
}

// ===== MAIN =====
int main() {
    Segitiga s;

    inputData(s);          // prosedur input
    cetakSegitiga(s);      // prosedur cetak

    cout << "\nTotal karakter yang dicetak: "
         << hitungTotalKarakter(s.n) << endl; // fungsi

    return 0;
}
