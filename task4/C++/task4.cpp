#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int play(int n, int m, const vector<long long>& a) {
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] + a[i];
    }

    int start = 0;               
    int last_taken = 0;          
    long long score_pavel = 0, score_vika = 0;
    bool pavel_turn = true;      

    while (start < n) {
        int remaining = n - start;
        int max_k = min(m, remaining);
        long long best_sum = LLONG_MIN;
        int best_k = -1;

      
        for (int k = 1; k <= max_k; ++k) {

            if (k == last_taken) continue;

            long long sum = pref[start + k] - pref[start];
            if (sum > best_sum || (sum == best_sum && k < best_k)) {
                best_sum = sum;
                best_k = k;
            }
        }

        // по условию всегда есть допустимый ход (так как m >= 2, и last_taken может быть только одним числом)
        // но на всякий случай fallback – берём 1, если почему-то не нашли
        if (best_k == -1) {
            best_k = 1;
            best_sum = pref[start + 1] - pref[start];
        }

        // начисляем очки и сдвигаем начало
        if (pavel_turn) {
            score_pavel += best_sum;
        } else {
            score_vika += best_sum;
        }
        start += best_k;

        // запоминаем количество для следующего хода (оно станет запретом для противника)
        last_taken = best_k;

        // смена игрока
        pavel_turn = !pavel_turn;
    }

    return (score_pavel > score_vika) ? 1 : 0;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int result = play(n, m, a);
    cout << result << endl;

    return 0;
}