#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct LogEntry {
    string type;
    string date;
    string time;
    string message;
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    ifstream file("log_132.txt");
    if (!file) {
        cout << "Ошибка открытия log_132.txt\n";
        return 1;
    }

    // 1. Считаем строки, чтобы узнать размер массива.
    string line;
    size_t count = 0;
    while (getline(file, line)) {
        count++;
    }
    if (file.bad()) {
        cout << "Ошибка чтения файла\n";
        return 1;
    }
    file.clear();  // Снимаем флаг конца файла.
    file.seekg(0); // Возвращаемся к началу.

    // 2. Одна строка журнала соответствует одной структуре LogEntry.
    vector<LogEntry> logs(count);
    for (size_t i = 0; i < count; i++) {
        if (!getline(file, line)) {
            cout << "Не удалось прочитать строку " << i + 1 << '\n';
            return 1;
        }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        istringstream row(line);
        row >> logs[i].type >> logs[i].date >> logs[i].time;
        // Сообщение может состоять из нескольких слов.
        getline(row >> ws, logs[i].message);
        if (!row) {
            cout << "Неверный формат строки " << i + 1 << '\n';
            return 1;
        }
    }

    // 3. Считаем записи каждого типа.
    size_t info = 0;
    size_t errors = 0;
    size_t debug = 0;
    string lastError = "ошибок не было";
    for (size_t i = 0; i < count; i++) {
        string type = logs[i].type;
        if (type == "INFO" || type == "INFO_") {
            info++;
        } else if (type == "DEBUG") {
            debug++;
        } else if (type == "ERROR") {
            errors++;
            // Журнал уже отсортирован по времени.
            lastError = logs[i].date + " " + logs[i].time;
        } else {
            cout << "Неизвестный тип в строке " << i + 1 << '\n';
            return 1;
        }
    }

    // 4. Начиная с третьей строки, сравниваем сообщение с двумя предыдущими.
    for (size_t i = 2; i < count; i++) {
        string message = logs[i].message;
        if (message == logs[i - 1].message && message == logs[i - 2].message) {
            cout << "Повтор в строках " << i - 1 << "-" << i + 1 << ": " << message << '\n';
            break;
        }
    }

    double percent = 0;
    if (count > 0) percent = 100.0 * errors / count;
    cout << "Всего строк: " << count << '\n';
    cout << "INFO: " << info << '\n';
    cout << "ERROR: " << errors << '\n';
    cout << "DEBUG: " << debug << '\n';
    cout << "Последняя ошибка: " << lastError << '\n';
    cout << fixed << setprecision(2) << "Доля ошибок: " << percent << "%\n";
    return 0;
}
