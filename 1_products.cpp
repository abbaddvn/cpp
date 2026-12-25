#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// В файле поля идут подряд. Запрещаем компилятору добавлять промежутки.
#pragma pack(push, 1)
struct Header {
    char signature[4];
    uint32_t fileSize;
    uint32_t count;
    uint16_t version;
};

struct Product {
    uint8_t type;
    char name[40];
    uint32_t price;
    uint32_t quantity;
};
#pragma pack(pop)

static_assert(sizeof(Header) == 14);
static_assert(sizeof(Product) == 49);

int main() {
#ifdef _WIN32
    // Консоль Windows будет выводить текст в кодировке UTF-8.
    SetConsoleOutputCP(CP_UTF8);
#endif

    ifstream file("products_01.dat", ios::binary);
    Header header;
    if (!file.read(reinterpret_cast<char*>(&header), sizeof(header))) {
        cerr << "Cannot read products_01.dat header\n";
        return 1;
    }

    // У сигнатуры ровно 4 байта, завершающего нуля может не быть.
    string signature(header.signature, 4);
    cout << "Signature: " << signature << "\nSize: " << header.fileSize
         << "\nRecords: " << header.count << "\nVersion: " << header.version << '\n';
    // На фото последний знак похож и на цифру 0, и на букву O.
    if (signature != "BDT0" && signature != "BDTO") {
        cerr << "Invalid signature\n";
        return 1;
    }

    // Сверяем размер до выделения памяти под записи.
    file.seekg(0, ios::end);
    uint64_t expected = 14ULL + 49ULL * header.count;
    if (header.fileSize != expected || file.tellg() != streamoff(header.fileSize)) {
        cerr << "Invalid file size or record count\n";
        return 1;
    }
    file.seekg(sizeof(Header));

    vector<Product> products(header.count);
    for (Product& p : products) {
        if (!file.read(reinterpret_cast<char*>(&p), sizeof(p)) || p.type > 1) {
            cerr << "Invalid product record\n";
            return 1;
        }
        // Если имя заняло все 40 байт, не читаем за пределами массива.
        string name(p.name, 40);
        const char* type = p.type == 1 ? "with discount" : "no discount";
        cout << name.c_str() << " | " << type << " | " << p.price
             << " RUB | quantity: " << p.quantity << '\n';
    }

    uint64_t total = 0;
    uint64_t priceSum = 0;
    uint32_t discounts = 0;
    vector<Product> filtered;
    for (const Product& p : products) {
        // Для общей стоимости учитываем количество. Для среднего берём цену один раз.
        total += uint64_t(p.price) * p.quantity;
        priceSum += p.price;
        if (p.type == 1) ++discounts;
        if (p.price < 5000) filtered.push_back(p);
    }

    double average = 0;
    if (header.count > 0) average = double(priceSum) / header.count;
    cout << "Total: " << total << " RUB\n";
    cout << fixed << setprecision(2) << "Average: " << average << " RUB\n";
    cout << "Discounted: " << discounts << "\nFiltered: " << filtered.size() << '\n';

    // Сохраняем тот же формат. У нового файла свои размер и число записей.
    if (filesystem::exists("filtered.dat")) {
        cerr << "filtered.dat already exists. Use a new folder.\n";
        return 1;
    }
    Header result = header;
    result.count = static_cast<uint32_t>(filtered.size());
    result.fileSize = 14 + 49 * result.count;
    ofstream out("filtered.dat", ios::binary);
    out.write(reinterpret_cast<const char*>(&result), sizeof(result));
    for (const Product& p : filtered) {
        out.write(reinterpret_cast<const char*>(&p), sizeof(p));
    }
    out.close();
    if (!out) {
        cerr << "Cannot write filtered.dat\n";
        return 1;
    }
    return 0;
}
