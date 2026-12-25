#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    // 1. Впиши номер из названий обоих файлов, включая начальный ноль.
    string variant = "04";

    // Смещения указаны в байтах, поэтому оба файла открываем в бинарном режиме.
    ifstream bin("student_offsets_" + variant + ".bin", ios::binary);
    ifstream txt("student_task_" + variant + ".txt", ios::binary);
    if (!bin || !txt) {
        cout << "Ошибка открытия файла. Проверь вариант " << variant << '\n';
        return 1;
    }

    // 2. Первое число в файле — количество смещений.
    uint32_t count;
    bin.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!bin) {
        cout << "Не удалось прочитать количество смещений\n";
        return 1;
    }

    // 3. Читаем весь текст, включая пробелы и переводы строк.
    string text;
    char ch;
    while (txt.get(ch)) {
        text += ch;
    }
    if (txt.bad()) {
        cout << "Ошибка чтения текста\n";
        return 1;
    }

    // 4. Каждое смещение даёт один байт сообщения.
    string message;
    uint64_t position = 0;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t offset;
        bin.read(reinterpret_cast<char*>(&offset), sizeof(offset));
        if (!bin) {
            cout << "Не удалось прочитать смещение номер " << i + 1 << '\n';
            return 1;
        }

        // Первая позиция считается от нуля, остальные — от предыдущей.
        position += offset;
        if (position >= text.size()) {
            cout << "Позиция " << position << " выходит за границы файла\n";
            return 1;
        }
        message += text[position];
    }

    cout << "Смещений: " << count << '\n';
    cout << message << '\n';
    return 0;
}
