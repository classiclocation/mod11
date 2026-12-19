#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#include <iostream>
#include <fstream>
#include <string>
#include <codecvt>
#include <locale>
#include <cwchar>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const locale utf8(locale::classic(), new codecvt_utf8_utf16<wchar_t>);

// Task 1
void compareFiles() {
    ifstream file1("file1.txt");
    ifstream file2("file2.txt");
    if (!file1 || !file2) {
        cout << "Cannot open input files\n";
        return;
    }

    string line1, line2;
    int number = 0;
    bool same = true;

    while (file1.peek() != EOF || file2.peek() != EOF) {
        number++;
        if (!getline(file1, line1)) {
            line1 = "[missing]";
        }
        if (!getline(file2, line2)) {
            line2 = "[missing]";
        }

        if (!file1 || !file2 || line1 != line2) {
            same = false;
            cout << "Line " << number << "\n";
            cout << "File 1: " << line1 << "\n";
            cout << "File 2: " << line2 << "\n";
        }
    }
    if (same) {
        cout << "All lines match\n";
    }
}

// Task 2
void writeStatistics() {
    wifstream file("file1.txt");
    file.imbue(utf8);
    if (!file) {
        cout << "Cannot open file1.txt\n";
        return;
    }

    int characters = 0, lines = 0, vowels = 0, consonants = 0, digits = 0;
    bool newLine = true;
    wchar_t ch;
    while (file.get(ch)) {
        if (characters == 0 && ch == 0xFEFF) {
            continue;
        }
        if (newLine) {
            lines++;
        }
        newLine = (ch == '\n');
        characters++;
        if (wcschr(L"aeiouAEIOUаеєиіїоуюяёыэАЕЄИІЇОУЮЯЁЫЭ", ch)) {
            vowels++;
        } else if (wcschr(L"bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ"
                          L"бвгґджзйклмнпрстфхцчшщБВГҐДЖЗЙКЛМНПРСТФХЦЧШЩ", ch)) {
            consonants++;
        } else if (ch >= '0' && ch <= '9') {
            digits++;
        }
    }

    ofstream result("statistics.txt");
    if (!result) {
        cout << "Cannot create statistics.txt\n";
        return;
    }
    result << "Characters: " << characters << "\n";
    result << "Lines: " << lines << "\n";
    result << "Vowels: " << vowels << "\n";
    result << "Consonants: " << consonants << "\n";
    result << "Digits: " << digits << "\n";
}

// Task 3
void encryptFile(bool ukrainian = false) {
    wifstream file("original.txt");
    if (!file) {
        cout << "Cannot open original.txt\n";
        return;
    }
    wofstream result("encrypted.txt");
    if (!result) {
        cout << "Cannot create encrypted.txt\n";
        return;
    }
    file.imbue(utf8);
    result.imbue(utf8);

    int key = 3;
    wstring alphabet[] = {
        L"abcdefghijklmnopqrstuvwxyz",
        L"ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя",
        L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
    };
    if (ukrainian) {
        alphabet[2] = L"абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";
        alphabet[3] = L"АБВГҐДЕЄЖЗИІЇЙКЛМНОПРСТУФХЦЧШЩЬЮЯ";
    }

    wchar_t ch;
    while (file.get(ch)) {
        for (int i = 0; i < 4; i++) {
            size_t pos = alphabet[i].find(ch);
            if (pos != wstring::npos) {
                ch = alphabet[i][(pos + key) % alphabet[i].size()];
                break;
            }
        }
        result << ch;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    compareFiles();
    writeStatistics();
    encryptFile();
    return 0;
}
