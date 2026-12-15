#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <limits>
#include <algorithm>
#include <cstdint>

using namespace std;

// ============================================================================
// LOP SO LON TU CAI DAT (HE CO SO 10^9 - DUNG THU VIEN CHUAN C++)
// ============================================================================
struct BigInt {
    static const uint32_t BASE = 1000000000U;
    vector<uint32_t> d;

    BigInt(uint64_t v = 0) {
        if (v > 0) {
            while (v > 0) {
                d.push_back((uint32_t)(v % BASE));
                v /= BASE;
            }
        }
    }

    static BigInt fromString(const string& s) {
        BigInt res;
        for (int i = (int)s.size(); i > 0; i -= 9) {
            int start = max(0, i - 9);
            uint32_t chunk = (uint32_t)stoul(s.substr(start, i - start));
            res.d.push_back(chunk);
        }
        res.trim();
        return res;
    }

    void trim() {
        while (!d.empty() && d.back() == 0) {
            d.pop_back();
        }
    }

    bool isZero() const { return d.empty(); }
    bool isOdd() const { return !d.empty() && (d[0] % 2 == 1); }
    bool isEven() const { return d.empty() || (d[0] % 2 == 0); }

    static int cmp(const BigInt& a, const BigInt& b) {
        if (a.d.size() != b.d.size()) return (a.d.size() < b.d.size()) ? -1 : 1;
        for (int i = (int)a.d.size() - 1; i >= 0; i--) {
            if (a.d[i] != b.d[i]) return (a.d[i] < b.d[i]) ? -1 : 1;
        }
        return 0;
    }

    bool operator==(const BigInt& o) const { return cmp(*this, o) == 0; }
    bool operator!=(const BigInt& o) const { return cmp(*this, o) != 0; }
    bool operator<(const BigInt& o) const { return cmp(*this, o) < 0; }
    bool operator<=(const BigInt& o) const { return cmp(*this, o) <= 0; }
    bool operator>(const BigInt& o) const { return cmp(*this, o) > 0; }
    bool operator>=(const BigInt& o) const { return cmp(*this, o) >= 0; }

    BigInt operator+(const BigInt& o) const {
        BigInt res;
        uint64_t carry = 0;
        size_t n = max(d.size(), o.d.size());
        res.d.resize(n, 0);
        for (size_t i = 0; i < n; i++) {
            uint64_t sum = carry;
            if (i < d.size()) sum += d[i];
            if (i < o.d.size()) sum += o.d[i];
            res.d[i] = (uint32_t)(sum % BASE);
            carry = sum / BASE;
        }
        if (carry > 0) res.d.push_back((uint32_t)carry);
        return res;
    }

    BigInt operator-(const BigInt& o) const {
        BigInt res;
        res.d.resize(d.size(), 0);
        int64_t borrow = 0;
        for (size_t i = 0; i < d.size(); i++) {
            int64_t cur = (int64_t)d[i] - borrow - (i < o.d.size() ? (int64_t)o.d[i] : 0LL);
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            }
            else {
                borrow = 0;
            }
            res.d[i] = (uint32_t)cur;
        }
        res.trim();
        return res;
    }

    BigInt operator*(const BigInt& o) const {
        if (isZero() || o.isZero()) return BigInt(0);
        BigInt res;
        res.d.assign(d.size() + o.d.size(), 0);
        for (size_t i = 0; i < d.size(); i++) {
            uint64_t carry = 0;
            for (size_t j = 0; j < o.d.size(); j++) {
                uint64_t cur = res.d[i + j] + (uint64_t)d[i] * o.d[j] + carry;
                res.d[i + j] = (uint32_t)(cur % BASE);
                carry = cur / BASE;
            }
            res.d[i + o.d.size()] += (uint32_t)carry;
        }
        res.trim();
        return res;
    }

    pair<BigInt, uint32_t> divModSmall(uint32_t m) const {
        BigInt q;
        q.d.resize(d.size(), 0);
        uint64_t rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; i--) {
            uint64_t cur = rem * BASE + d[i];
            q.d[i] = (uint32_t)(cur / m);
            rem = cur % m;
        }
        q.trim();
        return { q, (uint32_t)rem };
    }

    static pair<BigInt, BigInt> divMod(const BigInt& a, const BigInt& b) {
        if (a < b) return { BigInt(0), a };
        if (a == b) return { BigInt(1), BigInt(0) };

        BigInt q, r(0);
        q.d.assign(a.d.size(), 0);

        for (int i = (int)a.d.size() - 1; i >= 0; i--) {
            r.d.insert(r.d.begin(), a.d[i]);
            r.trim();

            uint32_t low = 0, high = BASE - 1, best = 0;
            while (low <= high) {
                uint32_t mid = low + (high - low) / 2;
                BigInt prod = b * BigInt(mid);
                if (prod <= r) {
                    best = mid;
                    low = mid + 1;
                }
                else {
                    if (mid == 0) break;
                    high = mid - 1;
                }
            }
            q.d[i] = best;
            r = r - (b * BigInt(best));
        }
        q.trim();
        r.trim();
        return { q, r };
    }

    BigInt operator/(const BigInt& o) const { return divMod(*this, o).first; }
    BigInt operator%(const BigInt& o) const { return divMod(*this, o).second; }
};

istream& operator>>(istream& is, BigInt& x) {
    string s;
    if (is >> s) {
        x = BigInt::fromString(s);
    }
    return is;
}

// ============================================================================
// PHAN 1: CAC HAM COT LOI VA THUAT TOAN CHO SO 64-BIT (CHUAN C++ MOI TRINH DICH)
// ============================================================================

// Tinh (a * b) % mod an toàn khong tran 64-bit
uint64_t mulMod64(uint64_t a, uint64_t b, uint64_t mod) {
    uint64_t result = 0;
    a %= mod;
    while (b > 0) {
        if (b & 1ULL) {
            if (result >= mod - a) result = result - (mod - a);
            else result += a;
        }
        if (a >= mod - a) a = a - (mod - a);
        else a <<= 1;
        b >>= 1;
    }
    return result;
}

// Tinh (base^exp) % mod nhanh cho kieu 64-bit
uint64_t modPow64(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1 % mod;
    uint64_t b = base % mod;
    while (exp > 0) {
        if (exp & 1ULL) {
            result = mulMod64(result, b, mod);
        }
        b = mulMod64(b, b, mod);
        exp >>= 1;
    }
    return result;
}

// Tinh ky hieu Jacobi (a / n) voi n la so le > 0
int jacobi64(uint64_t a, uint64_t n) {
    a %= n;
    int result = 1;
    while (a != 0) {
        while (a % 2 == 0) {
            a /= 2;
            uint64_t nMod8 = n % 8;
            if (nMod8 == 3 || nMod8 == 5) {
                result = -result;
            }
        }
        swap(a, n);
        if (a % 4 == 3 && n % 4 == 3) {
            result = -result;
        }
        a %= n;
    }
    return (n == 1) ? result : 0;
}

uint64_t randRange64(uint64_t low, uint64_t high, mt19937_64& rng) {
    uniform_int_distribution<uint64_t> dist(low, high);
    return dist(rng);
}

bool isPrimeFermat64(uint64_t n, int k, mt19937_64& rng) {
    if (n <= 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    for (int i = 0; i < k; i++) {
        uint64_t a = randRange64(2, n - 2, rng);
        if (modPow64(a, n - 1, n) != 1) return false;
    }
    return true;
}

bool isPrimeMillerRabin64(uint64_t n, int k, mt19937_64& rng) {
    if (n <= 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    uint64_t d = n - 1;
    int r = 0;
    while (d % 2 == 0) {
        d /= 2;
        r++;
    }

    for (int i = 0; i < k; i++) {
        uint64_t a = randRange64(2, n - 2, rng);
        uint64_t x = modPow64(a, d, n);
        if (x == 1 || x == n - 1) continue;

        bool composite = true;
        for (int j = 0; j < r - 1; j++) {
            x = mulMod64(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

bool isPrimeSolovayStrassen64(uint64_t n, int k, mt19937_64& rng) {
    if (n <= 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    for (int i = 0; i < k; i++) {
        uint64_t a = randRange64(2, n - 2, rng);
        int j = jacobi64(a, n);
        if (j == 0) return false;

        uint64_t modExpVal = modPow64(a, (n - 1) / 2, n);
        uint64_t expected = (j == 1) ? 1 : (n - 1);
        if (modExpVal != expected) return false;
    }
    return true;
}

// ============================================================================
// PHAN 2: CAC HAM COT LOI VA THUAT TOAN CHO SO LON (BigInt)
// ============================================================================

BigInt modPowBig(BigInt base, BigInt exp, const BigInt& mod) {
    BigInt result(1);
    BigInt b = base % mod;
    while (!exp.isZero()) {
        if (exp.isOdd()) {
            result = (result * b) % mod;
        }
        b = (b * b) % mod;
        exp = exp.divModSmall(2).first;
    }
    return result;
}

int jacobiBig(BigInt a, BigInt n) {
    a = a % n;
    int result = 1;
    while (!a.isZero()) {
        while (a.isEven()) {
            a = a.divModSmall(2).first;
            uint32_t nMod8 = n.divModSmall(8).second;
            if (nMod8 == 3 || nMod8 == 5) {
                result = -result;
            }
        }
        swap(a, n);
        if (a.divModSmall(4).second == 3 && n.divModSmall(4).second == 3) {
            result = -result;
        }
        a = a % n;
    }
    return (n == BigInt(1)) ? result : 0;
}

BigInt randRangeBig(const BigInt& low, const BigInt& high, mt19937_64& rng) {
    BigInt span = high - low + BigInt(1);
    BigInt r(0);
    for (int i = 0; i < 8; i++) {
        r = r * BigInt(BigInt::BASE) + BigInt((uint32_t)(rng() % BigInt::BASE));
    }
    return low + (r % span);
}

bool isPrimeFermatBig(const BigInt& n, int k, mt19937_64& rng) {
    if (n <= BigInt(1)) return false;
    if (n == BigInt(2) || n == BigInt(3)) return true;
    if (n.isEven()) return false;

    BigInt two(2), nMinus1 = n - BigInt(1), nMinus2 = n - BigInt(2), one(1);
    for (int i = 0; i < k; i++) {
        BigInt a = randRangeBig(two, nMinus2, rng);
        if (modPowBig(a, nMinus1, n) != one) return false;
    }
    return true;
}

bool isPrimeMillerRabinBig(const BigInt& n, int k, mt19937_64& rng) {
    if (n <= BigInt(1)) return false;
    if (n == BigInt(2) || n == BigInt(3)) return true;
    if (n.isEven()) return false;

    BigInt one(1), two(2), nMinus1 = n - one, nMinus2 = n - two;
    BigInt d = nMinus1;
    int r = 0;
    while (d.isEven()) {
        d = d.divModSmall(2).first;
        r++;
    }

    for (int i = 0; i < k; i++) {
        BigInt a = randRangeBig(two, nMinus2, rng);
        BigInt x = modPowBig(a, d, n);
        if (x == one || x == nMinus1) continue;

        bool composite = true;
        for (int j = 0; j < r - 1; j++) {
            x = (x * x) % n;
            if (x == nMinus1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

bool isPrimeSolovayStrassenBig(const BigInt& n, int k, mt19937_64& rng) {
    if (n <= BigInt(1)) return false;
    if (n == BigInt(2) || n == BigInt(3)) return true;
    if (n.isEven()) return false;

    BigInt one(1), two(2), nMinus1 = n - one, nMinus2 = n - two;
    BigInt halfNMinus1 = nMinus1.divModSmall(2).first;

    for (int i = 0; i < k; i++) {
        BigInt a = randRangeBig(two, nMinus2, rng);
        int j = jacobiBig(a, n);
        if (j == 0) return false;

        BigInt modExpVal = modPowBig(a, halfNMinus1, n);
        BigInt expected = (j == 1) ? one : nMinus1;
        if (modExpVal != expected) return false;
    }
    return true;
}

// ============================================================================
// PHAN 3: GIAO DIEN NGUOI DUNG (MENU TUONG TAC)
// ============================================================================

void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printResult(bool probablePrime, int algoChoice, int k) {
    string algoName;
    if (algoChoice == 1) algoName = "Fermat";
    else if (algoChoice == 2) algoName = "Miller-Rabin";
    else algoName = "Solovay-Strassen";

    cout << "\n--- KET QUA ---\n";
    cout << "Thuat toan: " << algoName << " | So lan lap k = " << k << "\n";
    if (probablePrime) {
        cout << "Ket luan: Co kha nang cao la SO NGUYEN TO.\n";
    }
    else {
        cout << "Ket luan: Day la HOP SO (khong phai so nguyen to).\n";
    }
    cout << "---------------\n\n";
}

int main() {
    random_device rd;
    mt19937_64 rng(rd());

    while (true) {
        int modeChoice;
        cout << "====================================================\n";
        cout << "CHUONG TRINH KIEM TRA SO NGUYEN TO NGAU NHIEN\n";
        cout << "1. Kiem tra tren so 64-bit (nhan modulo an toan)\n";
        cout << "2. Kiem tra tren so lon (BigInt)\n";
        cout << "0. Thoat\n";
        cout << "Chon che do: ";
        if (!(cin >> modeChoice)) {
            clearBadInput();
            cout << "Vui long nhap so hop le!\n\n";
            continue;
        }

        if (modeChoice == 0) {
            cout << "Tam biet!\n";
            break;
        }
        if (modeChoice != 1 && modeChoice != 2) {
            cout << "Lua chon khong hop le. Vui long chon lai!\n\n";
            continue;
        }

        int algoChoice;
        cout << "\nChon thuat toan:\n";
        cout << "1. Fermat\n";
        cout << "2. Miller-Rabin\n";
        cout << "3. Solovay-Strassen\n";
        cout << "Lua chon cua ban: ";
        if (!(cin >> algoChoice) || algoChoice < 1 || algoChoice > 3) {
            clearBadInput();
            cout << "Thuat toan khong hop le. Vui long thu lai!\n\n";
            continue;
        }

        int k;
        cout << "Nhap so lan lap k (vi du: 5, 10, 20): ";
        if (!(cin >> k) || k <= 0) {
            clearBadInput();
            cout << "So lan lap k phai la so nguyen duong!\n\n";
            continue;
        }

        if (modeChoice == 1) {
            uint64_t n;
            cout << "Nhap so nguyen duong n (64-bit): ";
            if (!(cin >> n)) {
                clearBadInput();
                cout << "Gia tri n khong hop le!\n\n";
                continue;
            }

            bool ans = false;
            if (algoChoice == 1) ans = isPrimeFermat64(n, k, rng);
            else if (algoChoice == 2) ans = isPrimeMillerRabin64(n, k, rng);
            else ans = isPrimeSolovayStrassen64(n, k, rng);

            printResult(ans, algoChoice, k);
        }
        else {
            BigInt n;
            cout << "Nhap so nguyen duong n (so lon): ";
            if (!(cin >> n) || n.isZero()) {
                clearBadInput();
                cout << "Gia tri n khong hop le!\n\n";
                continue;
            }

            bool ans = false;
            if (algoChoice == 1) ans = isPrimeFermatBig(n, k, rng);
            else if (algoChoice == 2) ans = isPrimeMillerRabinBig(n, k, rng);
            else ans = isPrimeSolovayStrassenBig(n, k, rng);

            printResult(ans, algoChoice, k);
        }
    }

    return 0;
}