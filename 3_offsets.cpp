#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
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
    return 0;
}
