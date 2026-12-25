#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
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
    return 0;
}
