#include <iostream>
#include <vector>
#include <random>
#include <numeric>
#include <iomanip>

using namespace std;

vector<int> sieve_primes(int limit) {
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= limit; ++i)
        if (is_prime[i])
            for (int j = i * i; j <= limit; j += i)
                is_prime[j] = false;
    vector<int> primes;
    for (int i = 2; i <= limit; ++i)
        if (is_prime[i]) primes.push_back(i);
    return primes;
}

int mod(int base, int power, int modulo) {

    base %= modulo;
    //power %= modulo - 1;
    int result = 1;

    for (int i = 0; i < power; ++i) {
        result *= base;
        result %= modulo;
    }
    return result;
}

unsigned int bitLength(unsigned int n) {
    int len = 0;
    while (n) {
        ++len;
        n >>= 1;
    }
    return len;
}

uint64_t generate_F(int target_bits, const vector<int>& primes, mt19937& rng, vector<int>& usedPrimes) {
    // Генераторы случайных индексов и показателей степени
    uniform_int_distribution<size_t> prime_idx_dist(0, primes.size() - 1);
    uniform_int_distribution<int> exp_dist(1, 5);   // максимальная степень 5

    uint64_t F = 1;
    int current_bits = 1;   // битовая длина 1

    // Пытаемся накопить произведение, пока не достигнем нужной длины
    while (current_bits < target_bits) {
        // Случайное простое и степень
        int q = primes[prime_idx_dist(rng)];
        int alpha = exp_dist(rng);

        // Вычисляем q^alpha (используем встроенное возведение в степень)
        uint64_t q_pow = pow(uint64_t(q), alpha);

        uint64_t candidate = F * q_pow;
        int candidate_bits = bitLength(candidate);

        // Если результат не превышает целевую длину – принимаем
        if (candidate_bits <= target_bits) {
            F = candidate;
            current_bits = candidate_bits;
            usedPrimes.push_back(q);
        } else {
            // Если перелёт – пробуем меньшую степень (от alpha-1 до 1)
            bool found = false;
            for (int a = alpha - 1; a >= 1; --a) {
                q_pow = pow(uint64_t(q), a);
                candidate = F * q_pow;
                candidate_bits = bitLength(candidate);
                if (candidate_bits <= target_bits) {
                    F = candidate; 
                    current_bits = candidate_bits;
                    usedPrimes.push_back(q);
                    found = true;
                    break;
                }
            }
            if (!found) {
                // Ни одна степень не подошла – пробуем другое простое (просто пропускаем итерацию)
                continue;
            }
        }
    }
    // Если после цикла длина оказалась меньше целевой (теоретически не должно случиться,
    // но на всякий случай доводим умножением на 2)
    while (bitLength(F) < target_bits) {
        uint64_t candidate = F * 2;
        if (bitLength(candidate) <= target_bits) {
            F = candidate;
        } else {
            break;
        }
    }

    return F;
}

uint64_t generate_R(int target_bits, mt19937& rng) {
    uint64_t R = rng();
    if (bitLength(R) < target_bits) {   
        while (bitLength(R) < target_bits) {
            R *= 2;
        }
    } else if (bitLength(R) > target_bits) {
        while (bitLength(R) > target_bits) {
            R /= 2;
        }
    }
    if (R % 2 == 1) R += 1;
    return R;
}

string test(uint64_t N, vector<int> usedPrimes, int t, mt19937& rng, int &rejected) {
    int a;
    uniform_int_distribution<int> rangeOfA(1, N);
    uniform_int_distribution<int> rangeOfUsedPrimes(0, usedPrimes.size() - 1);
    int firstIf = t;
    int secondIf = t;
    while (t > 0) {
        a = rangeOfA(rng);
        int q = usedPrimes[rangeOfUsedPrimes(rng)];
        int power = (N - 1) / q;
        uint64_t remain = mod(a, power, N);
/*         cout << "N - 1 = " << N - 1 << "    Used = " << q << "  pow = " << power << "   a = " << a << endl;
        cout << remain << endl; */
        if (mod(a, N - 1, N) != 1) {rejected++; firstIf--; return "N - composite";}
        else if(gcd(remain - 1, N) != 1) { rejected++; secondIf--;}
        t--;
    }
    if (secondIf == 0) return "N - probably composite"; 
    return "N - prime";
}

void calculation(int bites, mt19937& rng, int &rejected) {
    vector<int> primes = sieve_primes(500);
    vector<int> usedPrimes;
    uint64_t F, R, N;
    string isPrime;
    cout << setw(2) << "№ " << setw(8) << "Number" << setw(22) << "Result" << setw(28) << "Rejected" << endl;
    for (int i = 0; i < 10; i++){
        F = generate_F(bites / 2 + 1, primes, rng, usedPrimes);
        R = generate_R(bites / 2, rng);
        N = R * F + 1;
        isPrime = test(N, usedPrimes, 2, rng, rejected);
        cout << setw(2) << i + 1 << setw(8) << N << setw(28) << isPrime << setw(22) << rejected << endl;
        rejected = 0;
        usedPrimes.clear();
    }
}

int main() {

    mt19937 r(time(nullptr));

    int t = 2;
    int bites;
    int rejected = 0;

    cin >> bites;
    if (bites < 4 || bites > 32) {
        cout << "bites должен быть положительным и в интервале (4, 32)!" << endl;
        return 0;
    }

    calculation(bites, r, rejected);

    return 0;
}