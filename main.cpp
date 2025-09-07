#include <iostream>
#include <cmath>
#include <random>
#include <cstdint>
#include "mathfunc.h"

using namespace std;
 

enum MenuTasks {
    EXIT = 0,
    FERMAT_MOD = 1,
    BEZOUT_INVERSE = 2,
    MODULAR_INVERSE = 3,
    CONTINUED_FRACTION = 4,
};

//выводит менюшку
void showMenu(){
    cout << "=== Меню задач ===\n"
         << "1. Вычисление a^x mod p с проверкой условий теоремы Ферма\n"
         << "2. Вычисление c*d mod m = 1 (через коэфиценты Безу)\n"
         << "3. Вычисление c^-1 mod m = d\n"
         << "4. Элементы цепной дроби и решение уравнения Ъ * а + Ь * b = D\n"
         << "0. Выход\n"
         << "Выберите задачу: ";
}

//вычисляет a^x mod p
void fermatMod(){
    uint64_t a, x, p;
    cout << "Введите a, x, p через пробел: ";
    cin >> a >> x >> p; //ввод
    while (isPrime(p) == false){ //повторяет пока не введут простое 
        cout << "p должно быть простым" << endl;
        cout << "Введите p: ";
        cin >> p;
    }
    while (fermatTheoremCheck(p, a) == false){ 
        cout << "a^(p-1) mod p != 1" << endl;
        cout << "Введите p: ";
        cin >> p; //вводим p пока не выполняется т.Ферма
    }
    uint64_t result = fastPowMod(a, x, p);
    cout << "a^x mod p = " << result << endl;
}

//вычисляет с*d mod m = 1
void bezoutInverse() {
    while(true){
        uint64_t c, m;
        cout << "Введите c, m через пробел: ";
        cin >> c >> m;
        uint64_t d = findInv(c, m);
        if (d == -1) {
        cout << "Обратного элемента не существует, c и m должны быть взаимно просты" << endl;
        } else {
            cout << "Обратный элемент d = " << d << endl;
            cout << c << " * " << d << " mod " << m << " = " << (c * d) % m << endl;
            break;
        }
        
    }
}

void modularInverse(){
    while(true){
        uint64_t c, m;
        cout << "Введите c, m через пробел: ";
        cin >> c >> m;
        uint64_t d = findInv(c, m);
        if (d == -1) {
        cout << "Обратного элемента не существует, c и m должны быть взаимно просты" << endl;
        } else {
            cout << "Обратный элемент d = " << d << endl;
            cout << c << " * " << d << " mod " << m << " = " << (c * d) % m << endl;
            break;
        }
        
    }
}

//элементы цепной дроби
void continuedFraction(){
    uint64_t a, b, d;
    
    cout << "Решение уравнения ax + by = d в целых числах\n";
    cout << "Введите коэффициент a: ";
    cin >> a;
    cout << "Введите коэффициент b: ";
    cin >> b;
    cout << "Введите значение d: ";
    cin >> d;
    
    solveDiophant(a, b, d);
}


int main(){
    int choice;
    showMenu();
    cin >> choice;
        
    switch(choice) {
        case FERMAT_MOD: fermatMod(); break; //возведение в степень
        case BEZOUT_INVERSE: bezoutInverse(); break; //обратный элемент
        case MODULAR_INVERSE: modularInverse(); break; //почему они одинаковые:( мне страшно
        case CONTINUED_FRACTION: continuedFraction(); break; //цепная дробь
        case EXIT: return 0; //выход из программы*/
        default: cout << "Некорректный ввод!\n";
    }

}