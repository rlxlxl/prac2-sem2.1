#include <iostream>
#include <vector>
#include <fstream>
#include <cstdint>
#include <string>
#include <locale>
#include "mathfunc.h"

using namespace std;

enum MenuTasks {
    EXIT = 0,
    CIPHER = 1,
    ATTACK = 2,
};

void cipher() {
    cout << endl;
    //генерация ключей
    uint64_t p, g, x, y;

    do {
        cout << "Введите простое число p (минимум 257): ";
        cin >> p;
    } while (!isPrime(p) || p < 257);

    g = findPrimitiveRoot(p);
    cout << "Первообразный корень g: " << g << endl;

    x = getRandomNumber(2, p - 2);
    y = fastPowMod(g, x, p);

    cout << "Открытый ключ (p, g, y): (" << p << ", " << g << ", " << y << ")" << endl;
    cout << "Секретный ключ x: " << x << " (хранится в секрете)" << endl;

    //шифрование
    cin.ignore();
    string input;
    cout << "Введите текст для шифрования или путь к файлу (начинается с /): ";
    getline(cin, input);

    vector<pair<uint64_t, uint64_t>> ciphertext;
    string plaintext;
    bool isFile = false; //изначально не файл

    //является ли ввод путём к файлу
    if (!input.empty() && input[0] == '/') { //если первый элемент / то файл
        isFile = true;
        ifstream inFile(input);
        if (inFile.is_open()) {
            getline(inFile, plaintext, '\0'); //читаем весь файл
            inFile.close();
        } else {
            cerr << "Ошибка: не удалось открыть файл " << input << endl;
            return;
        }
    } else {
        plaintext = input;
    }

    ciphertext = encrypt(plaintext, p, g, y); //текст в шифротекст

    //обработка файлового ввода
    if (isFile) {
        //сохраняем зашифрованные данные
        ofstream outFile("topsecret.txt");
        if (outFile.is_open()) {
            for (const auto& pair : ciphertext) {
                outFile << pair.first << " " << pair.second << "\n";
            }
            outFile.close();
            cout << "Зашифрованные данные сохранены в файл 'topsecret.txt'" << endl;
        }

        //расшифровка и сохранение
        string decryptedText = decrypt(ciphertext, p, x);
        ofstream decFile("decrypted.txt");
        if (decFile.is_open()) {
            decFile << decryptedText;
            decFile.close();
            cout << "Расшифрованные данные сохранены в файл 'decrypted.txt'" << endl;
        }
    } 
    //обработка строкового ввода
    else {
        cout << "Зашифрованный текст (пары a, b):" << endl;
        for (const auto& pair : ciphertext) {
            cout << "(" << pair.first << ", " << pair.second << ") ";
        }
        cout << endl;

        string decryptedText = decrypt(ciphertext, p, x);
        cout << "\nРасшифрованное сообщение: " << decryptedText << endl; 
    }
}

void attack(){
    cout << endl;
    //генерация ключей
    uint64_t p, g, x, y;
    uint64_t fakex, fakey; //засланный казачок
    do {
        cout << "Введите простое число p (минимум 257): ";
        cin >> p;
    } while (!isPrime(p) || p < 257);

    g = findPrimitiveRoot(p);
    cout << "Первообразный корень g: " << g << endl;

    x = getRandomNumber(2, p - 2);
    fakex = getRandomNumber(2, p - 2);

    y = fastPowMod(g, x, p);
    fakey = fastPowMod(g, fakex, p);

    cout << "Открытый ключ (p, g, y): (" << p << ", " << g << ", " << y << ")" << endl;
    cout << "Секретный ключ x: " << x << " (хранится в секрете)" << endl;
    cout << endl;
    cout << "КЛЮЧ БЫЛ ПОДМЕНЕН" << endl;
    cout << "Подмененные x и y: " << fakex << ", " << fakey << endl;

    //шифрование
    cin.ignore();
    string plaintext;
    cout << "Введите текст для шифрования: ";
    getline(cin, plaintext);

    vector<pair<uint64_t, uint64_t>> ciphertext = encrypt(plaintext, p, g, fakey);

    cout << "Зашифрованный текст (пары a, b):" << endl;
    for (const auto& pair : ciphertext) {
        cout << "(" << pair.first << ", " << pair.second << ") ";
    }
    cout << endl;

    //злоумышленник перехватывает и расшифровывает
    string intercepted = decrypt(ciphertext, p, fakex);
    cout << "\n[Злоумышленник] Перехваченное сообщение: " << intercepted << endl;
    
    //модификация сообщения
    string modified = intercepted;
    cout << "\n[Злоумышленник] Введите текст для замены (или Enter чтобы оставить как есть): ";
    string new_text;
    getline(cin, new_text);
        
    if (!new_text.empty()) {
        modified = new_text;
        cout << "Сообщение изменено на: " << modified << endl;
    } else {
        modified += " [изменено]"; // Добавляем метку если не ввели новый текст
        cout << "Добавлена метка изменения: " << modified << endl;
    }
    
    //повторное шифрование модифицированного сообщения
    vector<pair<uint64_t, uint64_t>> fake_cipher = encrypt(modified, p, g, y);
    
    //расшифровка получателем
    string decryptedText = decrypt(fake_cipher, p, x);
    cout << "\n[Получатель] Расшифрованное сообщение: " << decryptedText << endl;
    
    //сравнение
    cout << "\nИтог MITM-атаки:"
         << "\nИсходное сообщение:  " << plaintext
         << "\nПерехваченное:      " << intercepted
         << "\nМодифицированное:   " << modified
         << "\nПолученное:         " << decryptedText << endl;
}


void showMenu(){
    cout << "=== Меню задач ===\n"
         << "1. Шифрование Эль-Гамаля\n"
         << "2. Эмуляция атаки MITM\n"
         << "0. Выход\n"
         << "Выберите задачу: ";
}



int main(){
    setlocale(LC_ALL, "ru");
    int choice;
    showMenu();
    cin >> choice;
        
    switch(choice) {
        case CIPHER: cipher(); break; 
        case ATTACK: attack(); break; 
        case EXIT: return 0; //выход из программы
        default: cout << "Некорректный ввод!\n";
    }

}