#ifndef MATHFUNCS_H
#define MATHFUNCS_H
#include <vector>
#include <cstdint>
#include <string>

using namespace std;

bool isPrime(uint64_t n, int k = 5);

bool fermatTheoremCheck(uint64_t p, uint64_t a);

uint64_t findInv(uint64_t c, uint64_t m);

uint64_t gcdEuclid(uint64_t a, uint64_t b, uint64_t& x, uint64_t& y);

uint64_t fastPowMod(uint64_t a, uint64_t x, uint64_t p);

vector<uint64_t> chainFraction(uint64_t a, uint64_t b);

int findPrimitiveRoot(int p);

int getRandomNumber(int min, int max);

vector<pair<uint64_t, uint64_t>> encrypt(const string& text, uint64_t p, uint64_t g, uint64_t y);

string decrypt(const vector<pair<uint64_t, uint64_t>>& ciphertext, uint64_t p, uint64_t x);

void solveDiophant(uint64_t a, uint64_t b, uint64_t c);

#endif