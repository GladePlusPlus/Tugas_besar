#include <iostream>
using namespace std;

int main() {
    int n;
    char x;
    cout<<"masukan jumlah baris : ", cin >> n;
    cout<<"masukan simbol : ", cin >> x;
    

    for (int i = 1; i <= n; i++) {
        
        for (int s = 1; s <= n - i; s++) {
            cout << " ";
        }
     
        for (int j = 1; j <= i; j++) {
            cout << x;
            if (j < i) {
                cout << " ";
            }
        }
        cout << endl;
    }
    return 0;
}