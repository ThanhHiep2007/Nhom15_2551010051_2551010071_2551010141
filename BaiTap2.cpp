#include <iostream>
using namespace std;

// Khai bao mang tinh toan cuc
bool laNTCoSo[32000];
int danhSachNT[4000];
int soLuongNT = 0;
bool laNTDoan[100005];

// 1. Sang cac so nguyen to co so den 31623
void sangCoSo() {
    for (int i = 0; i <= 31623; i++) {
        laNTCoSo[i] = true;
    }
    laNTCoSo[0] = false;
    laNTCoSo[1] = false;

    for (int i = 2; i * i <= 31623; i++) {
        if (laNTCoSo[i] == true) {
            for (int j = i * i; j <= 31623; j += i) {
                laNTCoSo[j] = false;
            }
        }
    }

    // Luu cac so nguyen to co so vao mang danhSachNT
    for (int i = 2; i <= 31623; i++) {
        if (laNTCoSo[i] == true) {
            danhSachNT[soLuongNT] = i;
            soLuongNT++;
        }
    }
}

// 2. Sang phan doan tren [m, n]
void sangPhanDoan(long long m, long long n) {
    if (m < 2) m = 2;
    if (m > n) {
        cout << "Khoang khong hop le (m phai <= n)!\n";
        return;
    }
    int doDai = n - m + 1;

    // Gan mac dinh tat ca cac so trong doan deu la so nguyen to
    for (int i = 0; i < doDai; i++) {
        laNTDoan[i] = true;
    }

    // Dung tung so nguyen to co so p de gach boi cua no trong doan [m, n]
    for (int i = 0; i < soLuongNT; i++) {
        long long p = danhSachNT[i];
        if (p * p > n) break;

        // Tim boi so dau tien cua p lon hon hoac bang m
        long long batDau = (m / p) * p;
        if (batDau < m) {
            batDau += p;
        }
        // Neu boi do nho hon p*p thi bat dau tu p*p
        if (batDau < p * p) {
            batDau = p * p;
        }

        // Gach bo cac boi so cua p trong doan [m, n]
        for (long long j = batDau; j <= n; j += p) {
            laNTDoan[j - m] = false;
        }
    }

    // In ket qua theo hang ngang cho de nhin
    cout << "Cac so nguyen to trong doan [" << m << ", " << n << "] la:\n";
    bool coSoNT = false;
    for (int i = 0; i < doDai; i++) {
        if (laNTDoan[i] == true) {
            cout << m + i << " ";
            coSoNT = true;
        }
    }
    if (!coSoNT) {
        cout << "Khong co so nguyen to nao!";
    }
    cout << "\n";
}

int main() {
    sangCoSo();

    int t;
    cout << "Nhap so luong bo test (t): ";
    cin >> t;

    int thuTu = 1;
    while (t > 0) {
        long long m, n;
        cout << "\n--- Bo test thu " << thuTu << " ---\n";
        cout << "Nhap hai so m va n (cach nhau dau cach): ";
        cin >> m >> n;

        sangPhanDoan(m, n);

        t--;
        thuTu++;
    }

    return 0;
}