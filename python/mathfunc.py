import random
import math
from typing import List, Tuple, Union

def fast_pow_mod(a: int, x: int, p: int) -> int:
    """быстрое возведение в степень по модулю"""
    res = 1
    a = a % p
    while x > 0:
        if x % 2 == 1:
            res = (res * a) % p
        a = (a * a) % p
        x = x // 2
    return res

def is_prime(n: int, k: int = 5) -> bool:
    """проверка на простоту тестом Миллера-Рабина"""
    if n <= 1:
        return False
    elif n <= 3:
        return True
    elif n % 2 == 0:
        return False

    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1

    for _ in range(k):
        a = random.randint(2, n - 2)
        x = fast_pow_mod(a, d, n)
        
        if x == 1 or x == n - 1:
            continue

        composite = True
        for __ in range(s - 1):
            x = fast_pow_mod(x, 2, n)
            if x == n - 1:
                composite = False
                break

        if composite:
            return False
    return True

def fermat_theorem_check(p: int, a: int) -> bool:
    """проверка малой теоремы Ферма"""
    if not is_prime(p):
        return False
    if a % p == 0:
        return False
    return fast_pow_mod(a, p - 1, p) == 1

def gcd_euclid(a: int, b: int) -> Tuple[int, int, int]: #кортеж чтобы сразу коэфиценты вернуть
    """расширенный алгоритм Евклида"""
    if b == 0:
        return (a, 1, 0) #равенство нулю
    else:
        gcd, x1, y1 = gcd_euclid(b, a % b) #рекурсивный вызов
        x = y1
        y = x1 - (a // b) * y1 #тоже самое что в с++
        return (gcd, x, y)

def find_inv(c: int, m: int) -> int:
    """нахождение обратного элемента c^-1 mod m"""
    gcd, x, y = gcd_euclid(c, m)
    if gcd != 1:
        return -1
    else:
        return x % m #абсолютно ничего необычного, арифметика как в с++

def chain_fraction(a: int, b: int) -> List[int]:
    """представление числа в виде цепной дроби"""
    cont_frac = []
    while b != 0:
        cont_frac.append(a // b)
        a, b = b, a % b
    return cont_frac

def solve_diophant(a: int, b: int, d: int):
    """решение уравнения ax + by = d в целых числах"""

    gcd, x, y = gcd_euclid(a, b)
    
    if d % gcd != 0:
        print(f"Уравнение {a}x + {b}y = {d} не имеет решений в целых числах")
        return
    
    k = d // gcd
    x0 = x * k
    y0 = y * k
    
    print(f"Общее решение уравнения {a}x + {b}y = {d}:")
    print(f"x = {x0} + {b // gcd} * t")
    print(f"y = {y0} - {a // gcd} * t")
    print("где t - любое целое число\n")
    
    print("Примеры частных решений:")
    for t in range(-2, 3):
        xt = x0 + (b // gcd) * t
        yt = y0 - (a // gcd) * t
        print(f"При t = {t}: (x = {xt}, y = {yt}) → {a}*{xt} + {b}*{yt} = {a * xt + b * yt}")

def find_primitive_root(p: int) -> int:
    """нахождение первообразного корня"""
    if not is_prime(p):
        return -1
    
    phi = p - 1
    factors = []
    
    temp = phi
    i = 2
    while i * i <= temp:
        if temp % i == 0:
            factors.append(i)
            while temp % i == 0:
                temp //= i
        i += 1
    if temp > 1:
        factors.append(temp)
    
    for r in range(2, p + 1):
        flag = True
        for factor in factors:
            if fast_pow_mod(r, phi // factor, p) == 1:
                flag = False
                break
        if flag:
            return r
    return -1

def get_random_number(min_val: int, max_val: int) -> int:
    """генерация случайного числа в диапазоне"""
    return random.randint(min_val, max_val)

def encrypt(text: str, p: int, g: int, y: int) -> List[Tuple[int, int]]:
    """Шифрование текста"""
    ciphertext = []
    for c in text:
        m = ord(c)
        k = get_random_number(2, p - 2)
        a = fast_pow_mod(g, k, p)
        b = (fast_pow_mod(y, k, p) * m) % p
        ciphertext.append((a, b))
    return ciphertext

def decrypt(ciphertext: List[Tuple[int, int]], p: int, x: int) -> str:
    """Расшифровка текста"""
    plaintext = []
    for a, b in ciphertext:
        ax = fast_pow_mod(a, x, p)
        inverse = fast_pow_mod(ax, p - 2, p)
        m = (b * inverse) % p
        plaintext.append(chr(m))
    return ''.join(plaintext)