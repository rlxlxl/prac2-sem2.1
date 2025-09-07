import sys
import io
from mathfunc import *


sys.stdin = io.TextIOWrapper(sys.stdin.buffer, encoding='utf-8')
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8')

def cipher():
    print("\nГенерация ключей:")
    while True:
        p = int(input("Введите простое число p (минимум 1103): "))
        if is_prime(p) and p >= 1103:
            break
        print("Число должно быть простым и ≥257")

    g = find_primitive_root(p)
    print(f"Первообразный корень g: {g}")

    x = get_random_number(2, p - 2)
    y = fast_pow_mod(g, x, p)

    print(f"Открытый ключ (p, g, y): ({p}, {g}, {y})")
    print(f"Секретный ключ x: {x} (хранится в секрете)")

    plaintext = input("Введите текст для шифрования: ")
    ciphertext = encrypt(plaintext, p, g, y)

    print("Зашифрованный текст (пары a, b):")
    print(" ".join(f"({a}, {b})" for a, b in ciphertext))

    decrypted = decrypt(ciphertext, p, x)
    print(f"\nРасшифрованное сообщение: {decrypted}")

def attack():
    print("\nАтака MITM:")
    while True:
        p = int(input("Введите простое число p (минимум 1103): "))
        if is_prime(p) and p >= 257:
            break
        print("Число должно быть простым и ≥1103")

    g = find_primitive_root(p)
    print(f"Первообразный корень g: {g}")

    x = get_random_number(2, p - 2)
    fakex = get_random_number(2, p - 2)
    y = fast_pow_mod(g, x, p)
    fakey = fast_pow_mod(g, fakex, p)

    print(f"Открытый ключ (p, g, y): ({p}, {g}, {y})")
    print(f"Секретный ключ x: {x} (хранится в секрете)")
    print("\nКЛЮЧ БЫЛ ПОДМЕНЕН")
    print(f"Подмененные x и y: {fakex}, {fakey}")

    plaintext = input("Введите текст для шифрования: ")
    ciphertext = encrypt(plaintext, p, g, fakey)

    print("Зашифрованный текст (пары a, b):")
    print(" ".join(f"({a}, {b})" for a, b in ciphertext))

    intercepted = decrypt(ciphertext, p, fakex)
    print(f"\n[Злоумышленник] Перехваченное сообщение: {intercepted}")

    modified = input("[Злоумышленник] Введите текст для замены (или Enter чтобы оставить как есть): ")
    if not modified:
        modified = intercepted + " [изменено]"
        print(f"Добавлена метка изменения: {modified}")

    fake_cipher = encrypt(modified, p, g, y)
    decrypted = decrypt(fake_cipher, p, x)

    print("\nИтог MITM-атаки:")
    print(f"Исходное сообщение:  {plaintext}")
    print(f"Перехваченное:      {intercepted}")
    print(f"Модифицированное:   {modified}")
    print(f"Полученное:         {decrypted}")

def show_menu():
    print("\n=== Меню задач ===")
    print("1. Шифрование Эль-Гамаля")
    print("2. Эмуляция атаки MITM")
    print("0. Выход")
    return input("Выберите задачу: ")

def main():
    while True:
        choice = show_menu()
        if choice == '1':
            cipher()
        elif choice == '2':
            attack()
        elif choice == '0':
            break
        else:
            print("Некорректный ввод!")

if __name__ == "__main__":
    main()