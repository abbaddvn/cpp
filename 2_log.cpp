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
    // Консоль Windows будет выводить текст в кодировке UTF-8.
    SetConsoleOutputCP(CP_UTF8);
#endif

    ifstream file("log_132.txt");
    if (!file) {
        cerr << "Cannot open log_132.txt\n";
        return 1;
    }

    // Первый проход. Считаем строки, затем возвращаемся к началу.
    string line;
    size_t count = 0;
    while (getline(file, line)) {
        ++count;
    }
    if (file.bad()) {
        cerr << "Read error\n";
        return 1;
    }
    file.clear();
    file.seekg(0);

    // Второй проход. vector выделяет память для count структур.
    vector<LogEntry> logs(count);
    for (size_t i = 0; i < count; ++i) {
        if (!getline(file, line)) {
            cerr << "Read error on line " << i + 1 << '\n';
            return 1;
        }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        istringstream row(line);
        LogEntry& entry = logs[i];
        // Первые три поля читаем по словам, остаток строки — целиком.
        if (!(row >> entry.type >> entry.date >> entry.time)
            || !getline(row >> ws, entry.message)) {
            cerr << "Invalid line " << i + 1 << '\n';
            return 1;
        }
        if (entry.type == "INFO_") entry.type = "INFO";
    }

    size_t info = 0, errors = 0, debug = 0;
    string lastError = "none";
    for (size_t i = 0; i < count; ++i) {
        const LogEntry& entry = logs[i];
        if (entry.type == "INFO") {
            ++info;
        } else if (entry.type == "DEBUG") {
            ++debug;
        } else if (entry.type == "ERROR") {
            ++errors;
            // Журнал отсортирован. Каждая новая ошибка позднее предыдущей.
            lastError = entry.date + " " + entry.time;
        } else {
            cerr << "Unknown type on line " << i + 1 << '\n';
            return 1;
        }

        // У третьей записи индекс 2. Сравниваем только текст сообщения.
        if (i >= 2 && entry.message == logs[i - 1].message
                   && entry.message == logs[i - 2].message) {
            cout << "Repeated (lines " << i - 1 << "-" << i + 1 << "): "
                 << entry.message << '\n';
        }
    }

    double percent = 0;
    if (count > 0) percent = 100.0 * errors / count;
    cout << "Lines: " << count << "\nINFO: " << info << "\nERROR: " << errors
         << "\nDEBUG: " << debug << "\nLast error: " << lastError << '\n';
    cout << fixed << setprecision(2) << "Errors: " << percent << "%\n";
    return 0;
}
