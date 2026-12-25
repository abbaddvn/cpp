#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct LogEntry {
    string type;
    string date;
    string time;
    string message;
};

int main() {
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
    cout << "Lines: " << count << '\n';
    return 0;
}
