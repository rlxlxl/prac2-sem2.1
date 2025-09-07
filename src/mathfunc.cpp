#include "mathfunc.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <ctime>
#include <string>
#include <cstdint>
#include <cmath>

using namespace std;

//возведение в степень через двоичное представление
uint64_t fastPowMod(uint64_t a, uint64_t x, uint64_t p) {
    uint64_t res = 1;
    a %= p;  //уменьшаем a, чтобы избежать переполнения
    while (x > 0) {
        if (x % 2 == 1)
            res = (res * a) % p;
        a = (a * a) % p;  // a^2 mod p
        x /= 2;
    }
    return res;
}

//проверка на простоту тестом Миллера-Рабина
bool isPrime(uint64_t n, int k) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0) return false; //базовые проверки

    //представляем n-1 как d*2^s
    uint64_t d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }

    //проводим k тестов
    for (int i = 0; i < k; i++) {
        uint64_t a = 2 + rand() % (n - 3); //выбор случайного основания
        uint64_t x = fastPowMod(a, d, n);

        if (x == 1 || x == n - 1) continue; //первая проверка

        bool composite = true; //изначально предполагаем что составное
        for (int r = 1; r < s; r++) { //если не прошел первую проверку
            x = fastPowMod(x, 2, n); // возводим в квадрат и опять проверяем
            if (x == n - 1) {
                composite = false; //если получилось то простое
                break;
            }
        }

        if (composite) return false; //если не получилось составное
    }
    return true;
}

//проверка малой теоремы ферма
bool fermatTheoremCheck(uint64_t p, uint64_t a) {
    if (!isPrime(p)) return false;
    if (a % p == 0) return false;
    if (fastPowMod(a, p - 1, p) == 1) return true;
    return false;
}

//НОД двух чисел через расширенный алгоритм евклида
uint64_t gcdEuclid(uint64_t a, uint64_t b, uint64_t& x, uint64_t& y) { //x y коэфиценты безу
    if (b == 0) {
        x = 1;
        y = 0;
        return a; //скучные случаи когда один элемент 0
    }
    
    uint64_t x1, y1; //предыдущие коэфиценты
    uint64_t gcd = gcdEuclid(b, a % b, x1, y1); //рекурсивный вызов
    
    x = y1;
    y = x1 - (a / b) * y1; //вычисление новых коэфицентов
    
    return gcd;
}



//функция для нахождения обратного элемента c^-1 mod m
uint64_t findInv(uint64_t c, uint64_t m) {
    uint64_t x, y;
    uint64_t gcd = gcdEuclid(c, m, x, y); //вызываем функцию с нодом
    
    if (gcd != 1) {
        return -1;  //обратного элемента не существует
    } else {
        //приводим x к положительному значению по модулю m
        return (x % m + m) % m;
    }
}

//получаем элементы цепной дроби
vector<uint64_t> chainFraction(uint64_t a, uint64_t b) {

    cout << "Элементы цепной дроби: ";
    vector<uint64_t> contFrac; //вектор c элементами дроби
    while (b!=0) { //крутим до 0
        contFrac.push_back(a / b);
        uint64_t t = a;
        a = b; b = t%b;
    }

    for (auto elem : contFrac) {cout << elem << " "; } //рендж бейсд фор по ясным причинам
    cout << endl;

    return contFrac;

}

//решение уравнения
void solveDiophant(uint64_t a, uint64_t b, uint64_t c) {
    //проверка существования решения через gcdEuclid
    uint64_t x, y;
    uint64_t d = gcdEuclid(a, b, x, y);
    
    if (c % d != 0) {
        cout << "Решений нет: gcd(" << a << ", " << b << ") = " << d << " не делит " << c << endl;
        return;
    }

    //нормировка уравнения
    a /= d;
    b /= d;
    c /= d;

    //основной алгоритм через цепные дроби
    vector<uint64_t> cf = chainFraction(a, b);
    size_t n = cf.size();


    //вычисление подходящих дробей
    long P_prev2 = 0, P_prev1 = 1;
    long Q_prev2 = 1, Q_prev1 = 0;

    for (size_t i = 0; i < n; ++i) {
        long P = cf[i] * P_prev1 + P_prev2;
        long Q = cf[i] * Q_prev1 + Q_prev2;

        P_prev2 = P_prev1;
        P_prev1 = P;
        Q_prev2 = Q_prev1;
        Q_prev1 = Q;
    }

    //нахождение частного решения
    long x0, y0;
    if (n % 2 == 0) {
        x0 = Q_prev2 * c;
        y0 = -P_prev2 * c;
    } else {
        x0 = -Q_prev2 * c;
        y0 = P_prev2 * c;
    }


    //вывод результатов
    cout << "Решение методом цепных дробей:\n";
    cout << "Частное решение: x = " << x0 << ", y = " << y0 << endl;
    cout << "Общее решение:\n";
    cout << "x = " << x0 << " + " << b << " * t\n";
    cout << "y = " << y0 << " - " << a << " * t\n";
    cout << "где t - любое целое число" << endl;
}


//нахождениe первообразного корня
int findPrimitiveRoot(int p) {
    if (!isPrime(p)) return -1; //проверка на простоту (уже использовали)
    
    int phi = p - 1; //значение функции эйлера
    vector<int> factors; //вектор для делителей
    
    //факторизуем phi = p-1
    int temp = phi;
    for (int i = 2; i*i <= temp; ++i) { //находим все простые делители
        if (temp % i == 0) {
            factors.push_back(i); //заносим в вектор
            while (temp % i == 0) {
                temp /= i;
            }
        }
    }
    if (temp > 1) {
        factors.push_back(temp);
    }
    
    //проверяем кандидатов на первообразный корень
    for (int r = 2; r <= p; ++r) { //проверяем каждое число от 2 до p
        bool isroot = true;
        for (size_t i = 0; i < factors.size() && isroot; ++i) {
            if (fastPowMod(r, phi / factors[i], p) == 1) { //для каждого простого делителя проверяем условие первообразного корня
                isroot = false;
            }
        }
        if (isroot) {
            return r; //если для всех делителей оно выполняется
        }
    }
    return -1;
}

//генератор случайных чисел
int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

//шифрование
vector<pair<uint64_t, uint64_t>> encrypt(const string& text, uint64_t p, uint64_t g, uint64_t y) {
    vector<pair<uint64_t, uint64_t>> ciphertext;
    setlocale(LC_ALL, "ru");
    
    for (char c : text) {
        int m = static_cast<int>(c); //символ в число через приведение типов
        
        //случайное k (1 < k < p-1)
        uint64_t k = getRandomNumber(2, p - 2);
        
        //a = g^k mod p
        uint64_t a = fastPowMod(g, k, p);
        
        //b = (y^k * m) mod p
        uint64_t b = (fastPowMod(y, k, p) * m) % p;
        
        ciphertext.push_back(make_pair(a, b)); //делаем из них пару и заносим в вектор
    }
    
    return ciphertext;
}

//расшифровка
string decrypt(const vector<pair<uint64_t, uint64_t>>& ciphertext, uint64_t p, uint64_t x) {
    string plaintext;
    
    for (const auto& pair : ciphertext) { //пробег по парам
        uint64_t a = pair.first;
        uint64_t b = pair.second;
        
        uint64_t ax = fastPowMod(a, x, p);
        uint64_t inverse = fastPowMod(ax, p - 2, p);
        uint64_t m = (b * inverse) % p;
        
        plaintext += static_cast<char>(m); //число обратно в букву
    }
    
    return plaintext;
}