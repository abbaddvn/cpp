#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    // Открываем оба файла в бинарном режиме, чтобы сохранить позиции байтов
    ifstream bin("student_offsets_04.bin", ios::binary);
    ifstream txt("student_task_04.txt", ios::binary);

    // Читаем количество смещений
    uint32_t count;
    bin.read((char*)&count, sizeof(count));
    if (!bin || !txt) {
        cout << "Ошибка чтения файлов" << endl;
        return 1;
    }

    // Читаем весь текст вместе с пробелами
    string text;
    char ch;
    while (txt.get(ch)) {
        text += ch;
    }

    // Извлекаем секретное сообщение
    string message;
    uint64_t position = 0;
    uint32_t offset;

    for (uint32_t i = 0; i < count; i++) {
        bin.read((char*)&offset, sizeof(offset));
        if (!bin) return 1;

        position += offset;
        if (position >= text.size()) {
            cout << "Выход за границы файла" << endl;
            return 1;
        }
        message += text[position];
    }

    cout << "Количество смещений: " << count << endl;
    cout << message << endl;
    return 0;
}
