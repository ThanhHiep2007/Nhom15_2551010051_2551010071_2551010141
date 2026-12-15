#include <iostream>
using namespace std;

const int MAX = 5000005;
bool laSoNguyenTo[MAX];

class Solution {
public:
    int countPrimes(int n) {
        if (n <= 2) return 0;

        for (int i = 2; i < n; ++i) {
            laSoNguyenTo[i] = true;
        }
        laSoNguyenTo[0] = laSoNguyenTo[1] = false;

        for (long long i = 2; i * i < n; ++i) {
            if (laSoNguyenTo[i]) {
                for (long long j = i * i; j < n; j += i) {
                    laSoNguyenTo[j] = false;
                }
            }
        }

        int dem = 0;
        for (int i = 2; i < n; ++i) {
            if (laSoNguyenTo[i]) {
                dem++;
            }
        }
        return dem;
    }
};

int main() {
    int n;
    cout << "Nhap n: ";
    cin >> n;

    Solution sol;
    cout << "So luong so nguyen to nho hon " << n << " la: " << sol.countPrimes(n) << endl;

    return 0;
}