#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdint>
#include <filesystem>
#include <windows.h>
using namespace std;

// В файле между полями нет промежутков.
#pragma pack(push, 1)
struct Header {
    char signature[4];
    uint32_t fileSize, count;
    uint16_t version;
};

struct Product {
    uint8_t type;
    char name[40];
    uint32_t price, quantity;
};
#pragma pack(pop)

int main() {
    SetConsoleOutputCP(CP_UTF8);

    // Читаем заголовок
    ifstream file("products_01.dat", ios::binary);
    Header header;
    file.read((char*)&header, sizeof(header));
    if (!file) {
        cout << "Ошибка чтения заголовка\n";
        return 1;
    }

    string signature(header.signature, 4);
    cout << "Сигнатура: " << signature << endl;
    cout << "Размер файла: " << header.fileSize << endl;
    cout << "Записей: " << header.count << endl;
    cout << "Версия: " << header.version << endl;

    if (signature != "BDT0" && signature != "BDTO") {
        cout << "Неверная сигнатура\n";
        return 1;
    }

    if (header.fileSize != 14 + 49ULL * header.count) {
        cout << "Неверный размер в заголовке\n";
        return 1;
    }

    // Считаем стоимость и отбираем товары дешевле 5000 рублей
    uint64_t total = 0, priceSum = 0;
    int discounts = 0;
    vector<Product> filtered;
    Product p;

    for (uint32_t i = 0; i < header.count; i++) {
        file.read((char*)&p, sizeof(p));
        if (!file || p.type > 1) {
            cout << "Ошибка в записи " << i + 1 << endl;
            return 1;
        }

        string type = "без скидки";
        if (p.type == 1) {
            type = "со скидкой";
            discounts++;
        }

        string name(p.name, 40);
        cout << name.c_str() << " | " << type << " | " << p.price
             << " руб. | Количество: " << p.quantity << endl;

        total += uint64_t(p.price) * p.quantity;
        priceSum += p.price;
        if (p.price < 5000) filtered.push_back(p);
    }

    double average = 0;
    if (header.count > 0) average = double(priceSum) / header.count;
    cout << "Общая стоимость: " << total << " руб.\n";
    cout << fixed << setprecision(2) << "Средняя цена: " << average << " руб.\n";
    cout << "Со скидкой: " << discounts << endl;
    cout << "Дешевле 5000 руб.: " << filtered.size() << endl;

    // Обновляем заголовок и сохраняем выбранные записи
    if (filesystem::exists("filtered.dat")) {
        cout << "filtered.dat уже существует\n";
        return 1;
    }

    header.count = uint32_t(filtered.size());
    header.fileSize = 14 + 49 * header.count;
    ofstream out("filtered.dat", ios::binary);
    out.write((char*)&header, sizeof(header));
    for (Product item : filtered) {
        out.write((char*)&item, sizeof(item));
    }
    out.close();
    if (!out) {
        cout << "Ошибка записи filtered.dat\n";
        return 1;
    }
    return 0;
}
