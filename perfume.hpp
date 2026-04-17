
#ifndef PERFUME_HPP
#define PERFUME_HPP

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Perfume {
    string name, brand;
    double price;
    int volume;
public:
    Perfume() : price(0), volume(0) {}
    Perfume(const string& n, const string& b, double p, int v) : name(n), brand(b), price(p), volume(v) {}

    const string& getName() const { return name; }
    const string& getBrand() const { return brand; }
    double getPrice() const { return price; }
    int getVolume() const { return volume; }

    void setName(const string& n) { name = n; }
    void setBrand(const string& b) { brand = b; }
    void setPrice(double p) { price = p; }
    void setVolume(int v) { volume = v; }

    friend ostream& operator<<(ostream& os, const Perfume& p);
    friend istream& operator>>(istream& is, Perfume& p);
};

class SimpleList {
    struct Node {
        Perfume data;
        Node* next;
        Node(const Perfume& d, Node* n = nullptr) : data(d), next(n) {}
    };
    Node* head;
    int cnt;
public:
    SimpleList() : head(nullptr), cnt(0) {}
    ~SimpleList() { while (head) { Node* t = head; head = head->next; delete t; } }

    void push_back(const Perfume& p) {
        Node** cur = &head;
        while (*cur) cur = &((*cur)->next);
        *cur = new Node(p);
        cnt++;
    }

    void erase(int idx) {
        if (idx < 0 || idx >= cnt) return;
        Node** cur = &head;
        for (int i = 0; i < idx; i++) cur = &((*cur)->next);
        Node* t = *cur;
        *cur = (*cur)->next;
        delete t;
        cnt--;
    }

    Perfume& operator[](int idx) {
        Node* cur = head;
        for (int i = 0; i < idx; i++) cur = cur->next;
        return cur->data;
    }

    const Perfume& operator[](int idx) const {
        Node* cur = head;
        for (int i = 0; i < idx; i++) cur = cur->next;
        return cur->data;
    }

    int size() const { return cnt; }
    bool empty() const { return cnt == 0; }
    void clear() { while (head) { Node* t = head; head = head->next; delete t; } cnt = 0; }
};

class PerfumeDB {
    SimpleList data;
    string filename;
    void save();
public:
    PerfumeDB(const string& fname);
    ~PerfumeDB();
    void load();
    void show();
    void add(const Perfume& p);
    void remove(int idx);
    void edit(int idx);
    void search(const string& brand, double maxPrice);
    Perfume& operator[](int idx) { return data[idx]; }
    int size() { return data.size(); }
};

#endif