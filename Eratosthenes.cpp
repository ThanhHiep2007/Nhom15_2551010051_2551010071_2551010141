#include <iostream>
using namespace std;

const int GIOI_HAN = 5000005;
bool laSoNguyenTo[GIOI_HAN]; // Mang tinh toan cuc tranh tran bo nho Stack

// Ham liet ke cac so nguyen to <= n bang Sang Eratosthenes
void sangEratosthenes(int n, int danhSachNT[], int& soLuongNT) {
    soLuongNT = 0;
    if (n < 2) return;

    // Khoi tao tat ca cac so tu 0 den n mac dinh la so nguyen to
    for (int i = 0; i <= n; i++) {
        laSoNguyenTo[i] = true;
    }
    laSoNguyenTo[0] = false;
    laSoNguyenTo[1] = false;

    // Bat dau sang loai bo cac boi so
    for (int i = 2; i * i <= n; i++) {
        if (laSoNguyenTo[i] == true) {
            for (int j = i * i; j <= n; j += i) {
                laSoNguyenTo[j] = false;
            }
        }
    }

    // Luu ket qua cac so nguyen to tim duoc vao mang danhSachNT
    for (int i = 2; i <= n; i++) {
        if (laSoNguyenTo[i] == true) {
            danhSachNT[soLuongNT] = i;
            soLuongNT++;
        }
    }
}

int main() {
    int n = 30;
    int danhSachNT[100];
    int soLuongNT = 0;
    sangEratosthenes(n, danhSachNT, soLuongNT);

    cout << "Cac so nguyen to <= " << n << ": ";
    for (int i = 0; i < soLuongNT; i++) {
        cout << danhSachNT[i] << " ";
    }
    cout << "\n";
    return 0;
}
