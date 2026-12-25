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
    SetConsoleOutputCP(CP_UTF8);
#endif

    // 1. Читаем заголовок и проверяем формат.
    ifstream file("products_01.dat", ios::binary);
    if (!file) {
        cout << "Ошибка открытия products_01.dat\n";
        return 1;
    }

    Header header;
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!file) {
        cout << "Не удалось прочитать заголовок\n";
        return 1;
    }

    // У сигнатуры ровно 4 байта, завершающего нуля может не быть.
    string signature(header.signature, 4);
    cout << "Сигнатура: " << signature << '\n';
    cout << "Размер файла: " << header.fileSize << '\n';
    cout << "Записей: " << header.count << '\n';
    cout << "Версия: " << header.version << '\n';
    // На фото последний знак похож и на цифру 0, и на букву O.
    if (signature != "BDT0" && signature != "BDTO") {
        cout << "Неверная сигнатура\n";
        return 1;
    }

    // В начале 14 байт заголовка, затем по 49 байт на каждый товар.
    file.seekg(0, ios::end);
    uint64_t expected = 14ULL + 49ULL * header.count;
    if (header.fileSize != expected || file.tellg() != streamoff(header.fileSize)) {
        cout << "Неверный размер файла или число записей\n";
        return 1;
    }
    file.seekg(sizeof(Header));

    // 2. Читаем по одному товару. Храним только товары дешевле 5000 рублей.
    uint64_t total = 0;
    uint64_t priceSum = 0;
    uint32_t discounts = 0;
    vector<Product> filtered;

    for (uint32_t i = 0; i < header.count; i++) {
        Product p;
        file.read(reinterpret_cast<char*>(&p), sizeof(p));
        if (!file || p.type > 1) {
            cout << "Ошибка в записи номер " << i + 1 << '\n';
            return 1;
        }

        string type = "без скидки";
        if (p.type == 1) {
            type = "со скидкой";
            discounts++;
        }

        // Ограничиваем длину имени, даже если в конце нет нулевого байта.
        string name(p.name, 40);
        cout << name.c_str() << " | " << type << " | " << p.price
             << " руб. | Количество: " << p.quantity << '\n';

        total += uint64_t(p.price) * p.quantity;
        priceSum += p.price;
        if (p.price < 5000) filtered.push_back(p);
    }

    // 3. Для средней цены учитываем каждую запись один раз.
    double average = 0;
    if (header.count > 0) average = double(priceSum) / header.count;
    cout << "Общая стоимость: " << total << " руб.\n";
    cout << fixed << setprecision(2) << "Средняя цена: " << average << " руб.\n";
    cout << "Со скидкой: " << discounts << '\n';
    cout << "Дешевле 5000 руб.: " << filtered.size() << '\n';

    // 4. Сохраняем заголовок с новым размером и отобранные товары.
    if (filesystem::exists("filtered.dat")) {
        cout << "filtered.dat уже существует. Выбери другую папку.\n";
        return 1;
    }
    header.count = uint32_t(filtered.size());
    header.fileSize = 14 + 49 * header.count;
    ofstream out("filtered.dat", ios::binary);
    out.write(reinterpret_cast<const char*>(&header), sizeof(header));
    for (uint32_t i = 0; i < header.count; i++) {
        out.write(reinterpret_cast<const char*>(&filtered[i]), sizeof(Product));
    }
    out.close();
    if (!out) {
        cout << "Ошибка записи filtered.dat\n";
        return 1;
    }
    return 0;
}
