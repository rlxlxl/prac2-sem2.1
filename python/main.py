import random
import math
from mathfunc import *
from typing import List, Tuple, Union


def show_menu():
    """отображение меню"""
    print("=== Меню задач ===")
    print("1. Вычисление a^x mod p с проверкой условий теоремы Ферма")
    print("2. Вычисление c*d mod m = 1 (через коэффициенты Безу)")
    print("3. Вычисление c^-1 mod m = d")
    print("4. Представление числа в виде цепной дроби и решение уравнения")
    print("0. Выход")
    return input("Выберите задачу: ")

def menu_task1():
    """вычисление a^x mod p"""
    a, x, p = map(int, input("Введите a, x, p через пробел: ").split())
    while not is_prime(p):
        print("p должно быть простым")
        p = int(input("Введите p: "))
    while not fermat_theorem_check(p, a):
        print("a^(p-1) mod p != 1")
        p = int(input("Введите p: "))
    result = fast_pow_mod(a, x, p)
    print(f"a^x mod p = {result}")

def menu_task2():
    """вычисление обратного элемента"""
    while True:
        c, m = map(int, input("Введите c, m через пробел: ").split())
        d = find_inv(c, m)
        if d == -1:
            print("Обратного элемента не существует, c и m должны быть взаимно просты")
        else:
            print(f"Обратный элемент d = {d}")
            print(f"{c} * {d} mod {m} = {(c * d) % m}")
            break

def menu_task3():
    """аналогично menu_task2, так как функционал идентичен"""
    menu_task2()

def menu_task4():
    """цепная дробь"""
    a = int(input("Введите коэффициент a: "))
    b = int(input("Введите коэффициент b: "))
    d = int(input("Введите значение d: "))
    
    res = chain_fraction(a, b)
    print("Элементы цепной дроби:", ' '.join(map(str, res)))

    """решение диофантова уравнения (ЧЕРЕЗ ЕВКЛИДА ЧТОБЫ РАЗНИЦУ СМОТРЕТЬ ЕСЛИ ЧТО ВДРУГ)"""
    solve_diophant(a, b, d)


def main():
    """главная функция"""
    while True:
        choice = show_menu()
        
        if choice == '1':
            menu_task1()
        elif choice == '2':
            menu_task2()
        elif choice == '3':
            menu_task3()
        elif choice == '4':
            menu_task4()
        elif choice == '0':
            break
        else:
            print("Некорректный ввод!")

if __name__ == "__main__":
    main()