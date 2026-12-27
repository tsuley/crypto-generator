#include <iostream>
#include <sstream>
#include <string>
#include <openssl/rand.h>
using namespace std;

const int LIMIT = 64;

string toHex(const unsigned char data[], int n) {
    const string digits = "0123456789ABCDEF";
    string result;
    for (int i = 0; i < n; ++i) {
        result += digits[data[i] / 16];
        result += digits[data[i] % 16];
    }
    return result;
}

int main() {
    int n;
    string line, extra;
    unsigned char data[LIMIT];

    cout << "Длина в байтах (1-64): ";
    getline(cin, line);
    istringstream input(line);
    if (!(input >> n) || input >> extra) {
        cout << "Ошибка формата.\n";
        return 1;
    }
    if (n < 1 || n > LIMIT) {
        cout << "Ошибка диапазона.\n";
        return 2;
    }
    if (RAND_bytes(data, n) != 1) {
        cout << "Ошибка генерации.\n";
        return 3;
    }
    cout << "Результат: " << toHex(data, n) << '\n';
    return 0;
}
