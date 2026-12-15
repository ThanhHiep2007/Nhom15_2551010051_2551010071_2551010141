#include <iostream>
using namespace std;

// Ham kiem tra so nguyen to bang phuong phap chia thu toi uu 6k +- 1
bool kiemTraNguyenTo(long long n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    long long n;
    cout << "Nhap so nguyen n: ";
    if (cin >> n) {
        if (kiemTraNguyenTo(n))
            cout << n << " la so nguyen to.\n";
        else
            cout << n << " la hop so.\n";
    }
    return 0;
}
