#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
using namespace std;

// перевод строки в набор нулей и единиц
string toBin(string s) {
    string res = "";
    for (char c : s) {
        int x = (unsigned char)c;
        string part = "";
        for (int i = 7; i >= 0; i--) {
            part += ((x >> i) & 1) ? '1' : '0';
        }
        res += part;
    }
    return res;
}

// разбиение длинной строки на куски по n символов
vector<string> cut(string s, int n) {
    vector<string> v;
    for (int i = 0; i < (int)s.size(); i += n) {
        v.push_back(s.substr(i, n));
    }
    return v;
}

// перевод числа в двоичную строку длины len
string numToBin(int x, int len) {
    string s = "";
    for (int i = len - 1; i >= 0; i--) {
        s += ((x >> i) & 1) ? '1' : '0';
    }
    return s;
}

// сборка байтов из строки нулей и единиц
string binToText(string s) {
    string res = "";
    for (int i = 0; i + 8 <= (int)s.size(); i += 8) {
        int x = 0;
        for (int j = 0; j < 8; j++) {
            x = x * 2 + (s[i + j] - '0');
        }
        res += (char)x;
    }
    return res;
}

int main() {
    setlocale(0, "rus");

    ifstream fin("lab1.txt");
    if (!fin) {
        cout << "ne otkrylsya lab1.txt" << endl;
        return 1;
    }

    // чтение файла целиком
    string text = "", line;
    while (getline(fin, line)) text += line;
    fin.close();

    cout << "text: " << text << endl;

    string bin = toBin(text);
    cout << "bin: " << bin << endl;

    int n;
    cout << "vvedi dlinu vhodnogo slova: ";
    cin >> n;
    if (n <= 0 || n > (int)bin.size()) {
        cout << "plohaya dlina" << endl;
        return 1;
    }

    // разбиение на куски
    vector<string> parts = cut(bin, n);

    int m;
    cout << "vvedi dlinu kodov (1..9): ";
    cin >> m;
    if (m <= 0 || m > 9) {
        cout << "plohaya dlina kodov" << endl;
        return 1;
    }

    // максимальное число кодов длины m
    int maxCodes = 1 << m;
    if (maxCodes < (int)parts.size()) {
        cout << "ne hvataet kodov" << endl;
        return 1;
    }

    // перемешивание кусков, чтобы коды не шли по порядку
    vector<string> sh = parts;
    mt19937 rng((unsigned)time(0));
    shuffle(sh.begin(), sh.end(), rng);

    // словарь: кусок и код
    map<string, string> dict;
    for (int i = 0; i < (int)parts.size(); i++) {
        dict[sh[i]] = numToBin(i, m);
    }

    cout << "slovar:" << endl;
    for (auto &p : dict) {
        cout << p.first << " " << p.second << endl;
    }

    // кодирование
    string enc = "";
    for (string p : parts) enc += dict[p];

    // добавление нулей до кратности 8
    int pad = (8 - (int)enc.size() % 8) % 8;
    for (int i = 0; i < pad; i++) enc += '0';

    // запись в бинарный файл
    ofstream fout("encoded.bin", ios::binary);
    for (int i = 0; i + 8 <= (int)enc.size(); i += 8) {
        int x = 0;
        for (int j = 0; j < 8; j++) x = x * 2 + (enc[i + j] - '0');
        char c = (char)x;
        fout.write(&c, 1);
    }
    fout.close();

    cout << "encoded: " << enc << endl;

    // чтение из закодированного файла
    ifstream fin2("encoded.bin", ios::binary);
    string cur = "", all = "";
    char c;
    while (fin2.read(&c, 1)) {
        int x = (unsigned char)c;
        for (int i = 7; i >= 0; i--) {
            cur += ((x >> i) & 1) ? '1' : '0';
        }
        while ((int)cur.size() >= m) {
            all += cur.substr(0, m);
            cur = cur.substr(m);
        }
    }
    fin2.close();

    // удаление добавленных нулей
    if (pad > 0 && pad <= (int)all.size()) {
        all.erase(all.size() - pad);
    }

    // обратный словарь
    map<string, string> rev;
    for (auto &p : dict) rev[p.second] = p.first;

    // декодирование обратно в биты
    string decBits = "";
    for (int i = 0; i < (int)all.size(); i += m) {
        decBits += rev[all.substr(i, m)];
    }

    // перевод битов в текст
    string dec = binToText(decBits);
    cout << "decoded: " << dec << endl;

    ofstream fout2("decoded.txt");
    fout2 << dec;
    fout2.close();

    return 0;
}