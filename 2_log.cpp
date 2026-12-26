#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <windows.h>
using namespace std;

struct LogEntry {
    string type, date, time, message;
};

int main() {
    SetConsoleOutputCP(CP_UTF8);

    ifstream file("log_132.txt");
    if (!file) {
        cout << "Ошибка открытия файла\n";
        return 1;
    }

    // Читаем журнал по строкам и заполняем динамический массив
    vector<LogEntry> logs;
    string line, lastError = "ошибок не было";
    int info = 0, errors = 0, debug = 0;

    while (getline(file, line)) {
        istringstream row(line);
        LogEntry entry;
        row >> entry.type >> entry.date >> entry.time;
        getline(row >> ws, entry.message);
        if (!row) {
            cout << "Ошибка в строке " << logs.size() + 1 << endl;
            return 1;
        }
        logs.push_back(entry);

        // Журнал отсортирован, поэтому запоминаем последнюю ошибку
        if (entry.type == "INFO" || entry.type == "INFO_") info++;
        else if (entry.type == "DEBUG") debug++;
        else if (entry.type == "ERROR") {
            errors++;
            lastError = entry.date + " " + entry.time;
        } else {
            cout << "Неизвестный тип записи" << endl;
            return 1;
        }
    }

    // Сравниваем три соседних сообщения
    size_t count = logs.size();
    for (size_t i = 2; i < count; i++) {
        string message = logs[i].message;
        if (message == logs[i - 1].message && message == logs[i - 2].message) {
            cout << "Повтор в строках " << i - 1 << "-" << i + 1 << ": " << message << endl;
            break;
        }
    }

    double percent = 0;
    if (count > 0) percent = 100.0 * errors / count;
    cout << "Всего строк: " << count << endl;
    cout << "INFO: " << info << endl;
    cout << "ERROR: " << errors << endl;
    cout << "DEBUG: " << debug << endl;
    cout << "Последняя ошибка: " << lastError << endl;
    cout << fixed << setprecision(2) << "Доля ошибок: " << percent << "%" << endl;
    return 0;
}
