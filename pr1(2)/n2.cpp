#include <iostream>
#include <vector>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <iomanip>
#include <random>
#include <bitset>
#include <limits>
#include <string>
#include <sstream>

using namespace std;

// Генерация таблицы простых чисел до n с помощью решета Эратосфена
vector<long long> EratosthenesSieve(long long n) {
    if (n < 2) return {};
    
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (long long i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (long long j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }

    vector<long long> primeNumbers;
    for (long long i = 2; i <= n; i++) {
        if (isPrime[i]) {
            primeNumbers.push_back(i);
        }
    }

    return primeNumbers;
}

// Быстрое возведение в степень по модулю
long long modPow(long long a, long long x, long long p) {
    if (p == 1) return 0;
    
    long long result = 1;
    a = a % p;
    
    while (x > 0) {
        if (x % 2 == 1) {
            result = (result * a) % p;
        }
        a = (a * a) % p;
        x = x / 2;
    }
    
    return result;
}

// Расширенный алгоритм Евклида для нахождения обратного элемента
long long modInverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;
    
    if (m == 1) return 0;
    
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m;
        a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    
    if (x1 < 0) x1 += m0;
    
    return x1;
}

// Генерация случайного числа в диапазоне [min, max]
long long randomInRange(long long min, long long max) {
    if (min > max) swap(min, max);
    
    random_device rd;
    mt19937_64 gen(rd());
    uniform_int_distribution<long long> dis(min, max);
    
    return dis(gen);
}

// Генерация случайного вещественного числа в диапазоне [0, 1]
double randomDouble() {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dis(0.0, 1.0);
    
    return dis(gen);
}

// Тест Миллера-Рабина для проверки простоты
bool millerRabinTest(long long n, int k) {
    if (n <= 1 || n == 4) return false;
    if (n <= 3) return true;
    if (n % 2 == 0) return false;

    // Находим d такое, что n-1 = 2^s * d
    long long d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }

    // Проводим k тестов
    for (int i = 0; i < k; i++) {
        // Случайное a в диапазоне [2, n-2]
        long long a = randomInRange(2, n - 2);
        
        long long x = modPow(a, d, n);
        
        if (x == 1 || x == n - 1) {
            continue;
        }
        
        bool composite = true;
        for (int j = 0; j < s - 1; j++) {
            x = modPow(x, 2, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
            if (x == 1) {
                return false;
            }
        }
        
        if (composite) {
            return false;
        }
    }
    
    return true;
}

// Проверка делимости на маленькие простые числа
bool hasSmallFactors(long long n, const vector<long long>& primes) {
    for (long long p : primes) {
        if (p * p > n) break;
        if (n % p == 0 && n != p) {
            return true;
        }
    }
    return false;
}

// Генерация простого числа заданной битовой длины с помощью теста Миллера
long long generatePrimeMiller(int bits, const vector<long long>& primes, int k) {
    if (bits < 2) return 2;
    if (bits == 2) return 3;
    
    long long min_val = (1LL << (bits - 1)) + 1;
    long long max_val = (1LL << bits) - 1;
    
    // Защита от переполнения
    if (min_val < 0 || max_val < 0 || min_val > max_val) {
        throw runtime_error("Invalid bit range");
    }
    
    int attempts = 0;
    const int MAX_ATTEMPTS = 10000;
    
    while (attempts < MAX_ATTEMPTS) {
        attempts++;
        
        // Генерируем случайное нечетное число заданной длины
        long long candidate = randomInRange(min_val, max_val);
        if (candidate % 2 == 0) candidate++;
        
        // Проверяем делимость на маленькие простые числа
        if (hasSmallFactors(candidate, primes)) {
            continue;
        }
        
        // Проверяем тестом Миллера-Рабина
        if (millerRabinTest(candidate, k)) {
            return candidate;
        }
    }
    
    throw runtime_error("Failed to generate prime after " + to_string(MAX_ATTEMPTS) + " attempts");
}

// Тест Поклингтона для проверки простоты
bool pocklingtonTest(long long n, const vector<long long>& primes) {
    if (n <= 1 || n % 2 == 0) return false;
    if (n <= 3) return true;
    
    // Факторизуем n-1
    long long n_minus_1 = n - 1;
    vector<pair<long long, int>> factors;
    
    for (long long p : primes) {
        if (p * p > n_minus_1) break;
        if (n_minus_1 % p == 0) {
            int exponent = 0;
            while (n_minus_1 % p == 0) {
                n_minus_1 /= p;
                exponent++;
            }
            factors.push_back({p, exponent});
        }
    }
    if (n_minus_1 > 1) {
        factors.push_back({n_minus_1, 1});
    }
    
    // Ищем свидетельство простоты
    for (int trial = 0; trial < 20; trial++) {
        long long a = randomInRange(2, n - 2);
        
        if (modPow(a, n - 1, n) != 1) {
            return false;
        }
        
        bool all_conditions = true;
        for (auto& factor : factors) {
            long long q = factor.first;
            if (modPow(a, (n - 1) / q, n) == 1) {
                all_conditions = false;
                break;
            }
        }
        
        if (all_conditions) {
            return true;
        }
    }
    
    return false;
}

// Генерация простого числа с помощью теста Поклингтона
long long generatePrimePocklington(int bits, const vector<long long>& primes) {
    long long min_val = (1LL << (bits - 1)) + 1;
    long long max_val = (1LL << bits) - 1;
    
    int attempts = 0;
    const int MAX_ATTEMPTS = 10000;
    
    while (attempts < MAX_ATTEMPTS) {
        attempts++;
        
        // Генерируем случайное нечетное число заданной длины
        long long candidate = randomInRange(min_val, max_val);
        if (candidate % 2 == 0) candidate++;
        
        // Проверяем делимость на маленькие простые числа
        if (hasSmallFactors(candidate, primes)) {
            continue;
        }
        
        // Проверяем тестом Поклингтона
        if (pocklingtonTest(candidate, primes)) {
            return candidate;
        }
    }
    
    throw runtime_error("Failed to generate prime after " + to_string(MAX_ATTEMPTS) + " attempts");
}

// Генерация простого числа по ГОСТ Р 34.10-94 (теорема Диемитко)
long long generatePrimeGOST(int t, long long q) {
    if (t <= 0 || q <= 1) {
        throw runtime_error("Invalid parameters for GOST prime generation");
    }
    
    // Проверяем, что q - простое число
    if (!millerRabinTest(q, 10)) {
        throw runtime_error("q must be a prime number");
    }
    
    const int MAX_ATTEMPTS = 10000;
    int attempts = 0;
    
    while (attempts < MAX_ATTEMPTS) {
        attempts++;
        
        // Шаг 1: Вычисление N
        double xi = randomDouble(); // случайное число в [0, 1]
        
        long long N = ceil(pow(2, t - 1) / q) + ceil((pow(2, t - 1) * xi) / q);
        
        // Если N нечетное, делаем четным
        if (N % 2 != 0) {
            N++;
        }
        
        // Шаг 2: Инициализация u = 0
        long long u = 0;
        const long long MAX_U = 4 * (q + 1); // ограничение согласно теореме
        
        while (u <= MAX_U) {
            // Шаг 3: Генерация кандидата p = (N + u) * q + 1
            long long p = (N + u) * q + 1;
            
            // Проверка размера
            if (p > (1LL << t)) {
                break; // p слишком большое, переходим к новому N
            }
            
            // Проверка условий теоремы Диемитко с a = 2
            if (modPow(2, p - 1, p) == 1 && modPow(2, (p - 1) / q, p) != 1) {
                // Дополнительная проверка тестом Миллера-Рабина для уверенности
                if (millerRabinTest(p, 5)) {
                    return p;
                }
            }
            
            // Увеличиваем u на 2
            u += 2;
        }
    }
    
    throw runtime_error("Failed to generate GOST prime after " + to_string(MAX_ATTEMPTS) + " attempts");
}

// Вероятностный тест на простоту
bool probabilisticTest(long long n, double max_error = 0.1) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0) return false;
    
    // Вычисляем необходимое количество итераций
    int k = ceil(log(max_error) / log(0.25));
    k = max(k, 1); // Минимум 1 итерация
    
    return millerRabinTest(n, k);
}

// Класс для реализации ГОСТ Р 34.10-94
class GOST341094 {
private:
    long long p;  // большое простое число
    long long q;  // простой делитель p-1
    long long a;  // генератор подгруппы порядка q
    long long x;  // закрытый ключ
    long long y;  // открытый ключ
    
public:
    GOST341094(long long prime_p, long long prime_q) {
        p = prime_p;
        q = prime_q;
        generateParameters();
    }
    
    // Генерация параметров a, x, y
    void generateParameters() {
        // Находим a такое, что a^q mod p = 1
        long long h;
        do {
            h = randomInRange(2, p - 2);
            a = modPow(h, (p - 1) / q, p);
        } while (a <= 1);
        
        // Генерируем закрытый ключ
        x = randomInRange(1, q - 1);
        
        // Вычисляем открытый ключ
        y = modPow(a, x, p);
    }
    
    // Хеш-функция (упрощенная версия)
    long long hashFunction(const string& message) {
        long long hash = 0;
        const long long MOD = 4294967291; // простое число < 2^32
        
        for (char c : message) {
            hash = (hash * 31 + c) % MOD;
        }
        
        // Приводим хеш к диапазону [0, q-1]
        return hash % q;
    }
    
    // Генерация подписи
    pair<long long, long long> sign(const string& message) {
        long long h = hashFunction(message);
        long long k, r, s;
        
        do {
            // Генерируем случайное k
            k = randomInRange(1, q - 1);
            
            // Вычисляем r = (a^k mod p) mod q
            r = modPow(a, k, p) % q;
            if (r == 0) continue;
            
            // Вычисляем s = (x*r + k*h) mod q
            s = (x * r + k * h) % q;
            if (s == 0) continue;
            
        } while (r == 0 || s == 0);
        
        return {r, s};
    }
    
    // Проверка подписи
    bool verify(const string& message, long long r, long long s) {
        if (r <= 0 || r >= q || s <= 0 || s >= q) {
            return false;
        }
        
        long long h = hashFunction(message);
        long long v = modInverse(h, q);
        long long z1 = (s * v) % q;
        long long z2 = ((q - r) * v) % q;
        
        long long u = (modPow(a, z1, p) * modPow(y, z2, p)) % p;
        u = u % q;
        
        return u == r;
    }
    
    // Вывод параметров
    void printParameters() {
        cout << "Параметры ГОСТ Р 34.10-94:" << endl;
        cout << "p = " << p << " (бит: " << (int)log2(p) + 1 << ")" << endl;
        cout << "q = " << q << " (бит: " << (int)log2(q) + 1 << ")" << endl;
        cout << "a = " << a << endl;
        cout << "x (закрытый) = " << x << endl;
        cout << "y (открытый) = " << y << endl;
    }
};

змер q в битах
        long long q = generatePrimeMiller(t_q, primes, 10);
        
        cout << "Сгенерировано начальное простое число q:" << endl;
        cout << "q = " << q << " (бит: " << (int)log2(q) + 1 << ")" << endl;
        
        // Генерируем большое простое число p по ГОСТ Р 34.10-94
        int t_p = 32; // размер p в битах
        long long p = generatePrimeGOST(t_p, q);
        
        cout << "Сгенерировано большое простое число p по ГОСТ Р 34.10-94:" << endl;
        cout << "p = " << p << " (бит: " << (int)log2(p) + 1 << ")" << endl;
        
        // Проверяем, что p-1 делится на q (основное требование ГОСТ)
        if ((p - 1) % q == 0) {
            cout << "✓ Проверка: p-1 делится на q" << endl;
        } else {
            cout << "✗ Ошибка: p-1 не делится на q" << endl;
        }
        
        // Создаем объект ГОСТ
        GOST341094 gost(p, q);
        gost.printParameters();
        
       
    }
}

// Функция для сравнения методов генерации простых чисел
void comparePrimeGenerationMethods() {
    cout << "\nСравнение методов генерации простых чисел" << endl;
    
    vector<long long> primes = EratosthenesSieve(500);
    int bits = 20;
    
    cout << "Генерация простых чисел размером " << bits << " бит:" << endl;
    cout << setw(15) << "Метод" << setw(15) << "Время (мс)" << setw(15) << "Результат" << endl;
    cout << string(45, '-') << endl;
    
    // Метод Миллера
    auto start = clock();
    long long prime_miller = generatePrimeMiller(bits, primes, 10);
    auto end = clock();
    cout << setw(15) << "Миллер" << setw(15) << (end - start) * 1000 / CLOCKS_PER_SEC 
         << setw(15) << prime_miller << endl;
    
    // Метод Поклингтона
    start = clock();
    long long prime_pocklington = generatePrimePocklington(bits, primes);
    end = clock();
    cout << setw(15) << "Поклингтон" << setw(15) << (end - start) * 1000 / CLOCKS_PER_SEC 
         << setw(15) << prime_pocklington << endl;
    
    // Метод ГОСТ (требуется начальное простое число)
    long long initial_q = generatePrimeMiller(bits / 2, primes, 10);
    start = clock();
    long long prime_gost = generatePrimeGOST(bits, initial_q);
    end = clock();
    cout << setw(15) << "ГОСТ" << setw(15) << (end - start) * 1000 / CLOCKS_PER_SEC 
         << setw(15) << prime_gost << endl;
}

int main() {
    try {
        // 1. Строим таблицу простых чисел до 500
        vector<long long> primes = EratosthenesSieve(500);
        cout << "Построена таблица простых чисел до 500 (" << primes.size() << " чисел)" << endl;
        
        // 2. Генерируем 10 простых чисел заданной длины
        int bits;
        cout << "Введите требуемую длину простых чисел в битах (рекомендуется 16-64): ";
        cin >> bits;
        
        if (bits < 2 || bits > 63) {
            cout << "Неподдерживаемая битовая длина. Используйте 2-63 бита." << endl;
            return 1;
        }
        
        vector<long long> primes_miller;
        vector<long long> primes_pocklington;
        
        cout << "\nГенерация 10 простых чисел методом Миллера:" << endl;
        for (int i = 0; i < 10; i++) {
            long long p = generatePrimeMiller(bits, primes, 10);
            primes_miller.push_back(p);
            cout << i+1 << ": " << p << " (0x" << hex << p << dec << ")" << endl;
        }
        
        cout << "\nГенерация 10 простых чисел методом Поклингтона:" << endl;
        for (int i = 0; i < 10; i++) {
            long long p = generatePrimePocklington(bits, primes);
            primes_pocklington.push_back(p);
            cout << i+1 << ": " << p << " (0x" << hex << p << dec << ")" << endl;
        }
        
        // 3. Генерация простых чисел методом ГОСТ
        cout << "\nГенерация 5 простых чисел методом ГОСТ Р 34.10-94:" << endl;
        vector<long long> primes_gost;
        long long initial_q = generatePrimeMiller(bits / 2, primes, 10);
        
        for (int i = 0; i < 5; i++) {
            try {
                long long p = generatePrimeGOST(bits, initial_q);
                primes_gost.push_back(p);
                cout << i+1 << ": " << p << " (0x" << hex << p << dec << ")" << endl;
                cout << "   Проверка: p-1 делится на q: " << ((p-1) % initial_q == 0 ? "ДА" : "НЕТ") << endl;
            } catch (const exception& e) {
                cout << i+1 << ": Ошибка: " << e.what() << endl;
            }
        }
        
        // 4. Проверка вероятностным тестом
        double max_error = 0.1;
        
        cout << "\nРезультаты проверки чисел Миллера вероятностным тестом:" << endl;
        for (int i = 0; i < 10; i++) {
            bool is_prime = probabilisticTest(primes_miller[i], max_error);
            cout << i+1 << ": " << primes_miller[i] << " - " << (is_prime ? "ПРОСТОЕ" : "СОСТАВНОЕ") << endl;
        }
        
        cout << "\nРезультаты проверки чисел ГОСТ вероятностным тестом:" << endl;
        for (int i = 0; i < primes_gost.size(); i++) {
            bool is_prime = probabilisticTest(primes_gost[i], max_error);
            cout << i+1 << ": " << primes_gost[i] << " - " << (is_prime ? "ПРОСТОЕ" : "СОСТАВНОЕ") << endl;
        }
        
        // 5. Демонстрация полной системы ГОСТ Р 34.10-94
        demonstrateGOST341094WithGOSTGeneration();
        
        // 6. Сравнение методов генерации
        comparePrimeGenerationMethods();
        
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
