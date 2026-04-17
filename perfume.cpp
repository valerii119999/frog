#include "perfume.hpp"
#include <sstream>

ostream& operator<<(ostream& os, const Perfume& p) {
    os << p.name << "|" << p.brand << "|" << p.price << "|" << p.volume;
    return os;
}

istream& operator>>(istream& is, Perfume& p) {
    string line;
    if (getline(is, line)) {
        stringstream ss(line);
        getline(ss, p.name, '|');
        getline(ss, p.brand, '|');
        ss >> p.price; ss.ignore();
        ss >> p.volume;
    }
    return is;
}

PerfumeDB::PerfumeDB(const string& fname) : filename(fname) { load(); }
PerfumeDB::~PerfumeDB() { save(); }

void PerfumeDB::save() {
    ofstream f(filename);
    for (int i = 0; i < data.size(); i++)
        f << data[i] << "\n";
}

void PerfumeDB::load() {
    data.clear();
    ifstream f(filename);
    if (!f) return;
    Perfume p;
    while (f >> p) data.push_back(p);
}

void PerfumeDB::show() {
    if (data.empty()) { cout << "Empty\n"; return; }
    for (int i = 0; i < data.size(); i++)
        cout << i << ". " << data[i].getName() << " | " << data[i].getBrand()
             << " | " << data[i].getPrice() << " руб. | " << data[i].getVolume() << " мл\n";
}

void PerfumeDB::add(const Perfume& p) { data.push_back(p); save(); }

void PerfumeDB::remove(int idx) { data.erase(idx); save(); }

void PerfumeDB::edit(int idx) {
    Perfume& p = data[idx];
    string n, b; double pr; int v;
    cout << "Название (" << p.getName() << "): "; cin >> n; if (!n.empty()) p.setName(n);
    cout << "Бренд (" << p.getBrand() << "): "; cin >> b; if (!b.empty()) p.setBrand(b);
    cout << "Цена (" << p.getPrice() << "): "; cin >> pr; if (pr > 0) p.setPrice(pr);
    cout << "Объём (" << p.getVolume() << "): "; cin >> v; if (v > 0) p.setVolume(v);
    save();
}

void PerfumeDB::search(const string& brand, double maxPrice) {
    for (int i = 0; i < data.size(); i++)
        if (data[i].getBrand() == brand && data[i].getPrice() <= maxPrice)
            cout << data[i].getName() << " | " << data[i].getPrice() << " rubles.\n";
}