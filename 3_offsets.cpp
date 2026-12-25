#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main(int argc, char* argv[]) {
#ifdef _WIN32
    // Консоль Windows будет выводить текст в кодировке UTF-8.
    SetConsoleOutputCP(CP_UTF8);
#endif

    // Номер храним строкой, чтобы в "04" сохранился ноль.
    string variant = "04";
    if (argc > 1) variant = argv[1];
    string binName = "student_offsets_" + variant + ".bin";
    string txtName = "student_task_" + variant + ".txt";

    // В Windows текстовый режим меняет переводы строк и сдвигает позиции.
    ifstream bin(binName, ios::binary);
    ifstream file(txtName, ios::binary);
    if (!bin || !file) {
        cerr << "Cannot open " << binName << " or " << txtName << '\n';
        return 1;
    }

    uint32_t count;
    if (!bin.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        cerr << "Cannot read offset count\n";
        return 1;
    }

    // get сохраняет все байты, включая пробелы и переводы строк.
    string text;
    char ch;
    while (file.get(ch)) {
        text += ch;
    }
    if (file.bad()) {
        cerr << "Text read error\n";
        return 1;
    }
    cout << "Offsets: " << count << "\nBytes: " << text.size() << '\n';

    string message;
    uint64_t position = 0;
    for (uint32_t i = 0; i < count; ++i) {
        // Читаем массив по одному числу, хранить его целиком не нужно.
        uint32_t offset;
        if (!bin.read(reinterpret_cast<char*>(&offset), sizeof(offset))) {
            cerr << "Missing offset #" << i + 1 << '\n';
            return 1;
        }
        // В первый раз получаем 0 + начальная позиция, дальше прибавляем шаг.
        position += offset;
        if (position >= text.size()) {
            cerr << "Offset #" << i + 1 << " out of bounds: " << position << '\n';
            return 1;
        }
        message += text[position];
    }
    cout << message << '\n';
    return 0;
}
