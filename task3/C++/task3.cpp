#include <iostream>
#include <cstdint>
#include <numeric>
#include <vector>

using namespace std;

// целочисленное возведение в степень
int64_t pow_int(int64_t base, int exp) {
    int64_t result = 1;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

int main() {
    // числа Эйлера E(n,k) для n = 1..10, k = 0..n-1
    int64_t E[11][11] = {0};
    E[1][0] = 1;
    for (int n = 2; n <= 10; ++n) {
        E[n][0] = 1;
        E[n][n-1] = 1;
        for (int k = 1; k < n-1; ++k) {
            E[n][k] = (n - k) * E[n-1][k-1] + (k + 1) * E[n-1][k];
        }
    }

    int a, b;
    cin >> a >> b;

    if (b == 1) {
        cout << "infinity" << endl;
        return 0;
    }

    // числитель N = sum_{k=0}^{a-1} E(a,k) * b^{a-k}
    int64_t N = 0;
    for (int k = 0; k < a; ++k) {
        N += E[a][k] * pow_int(b, a - k);
    }

    // знаменатель D = (b-1)^{a+1}
    int64_t D = pow_int(b - 1, a + 1);

    // сокращение дроби
    int64_t g = gcd(N, D);
    N /= g;
    D /= g;

    cout << N << "/" << D << endl;

    return 0;
}