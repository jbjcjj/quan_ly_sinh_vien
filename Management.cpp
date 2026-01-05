#include "Management.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>

using namespace std;

Management::~Management() {
    for (auto p : list) delete p;
}

bool Management::isIdExist(const string& id) const {
    for (auto p : list)
        if (p->getId() == id) return true;
    return false;
}

void Management::addPerson() {
    string type;
    cout << "1. Student\n2. Lecturer\n";
    do {
        cout << "Chon (1 hoac 2): ";
        getline(cin, type);
    } while (type != "1" && type != "2");

    string id;
    cout << "Nhap ID: ";
    getline(cin, id);
    if (id.empty() || isIdExist(id)) {
        cout << "ID da ton tai hoac khong hop le.\n";
        return;
    }

    Person* p = nullptr;
    if (type == "1") p = new Student();
    else p = new Lecturer();

    p->setId(id);
    p->input();
    list.push_back(p);
    cout << "Da them thanh cong!\n";
}

void Management::displayAll() const {
    if (list.empty()) { cout << "Danh sach rong.\n"; return; }
    for (auto p : list) {
        p->displayInfo();
        cout << "-----------------\n";
    }
}

void Management::searchById() const {
    string id;
    cout << "Nhap ID can tim: ";
    getline(cin, id);
    for (auto p : list)
        if (p->getId() == id) { p->displayInfo(); return; }
    cout << "Khong tim thay.\n";
}

void Management::deleteById() {
    string id;
    cout << "Nhap ID can xoa: ";
    getline(cin, id);
    for (auto it = list.begin(); it != list.end(); ++it) {
        if ((*it)->getId() == id) {
            delete* it;
            list.erase(it);
            cout << "Da xoa.\n";
            return;
        }
    }
    cout << "Khong tim thay.\n";
}

void Management::updateById() {
    string id;
    cout << "Nhap ID can sua: ";
    getline(cin, id);
    for (auto p : list) {
        if (p->getId() == id) {
            cout << "Nhap thong tin moi:\n";
            p->input();
            cout << "Da cap nhat.\n";
            return;
        }
    }
    cout << "Khong tim thay.\n";
}

void Management::sortByName() {
    sort(list.begin(), list.end(), [](Person* a, Person* b) {
        return a->getFullName() < b->getFullName();
        });
    cout << "Da sap xep theo ten A-Z.\n";
}

void Management::calculateTotalReward() const {
    long total = 0;
    for (auto p : list)
        total += p->calculateReward();
    cout << "Tong so tien thuong nha truong phai chi: " << total << " VND\n";
}

void Management::saveToFile(const string& filename) const {
    ofstream out(filename);
    for (auto p : list) {
        if (Student* s = dynamic_cast<Student*>(p)) {
            out << "Student;" << s->getId() << ";" << s->getFullName() << ";"
                << s->getDob() << ";" << s->getClassName() << ";" << s->getGpa() << "\n";
        }
        else if (Lecturer* l = dynamic_cast<Lecturer*>(p)) {
            out << "Lecturer;" << l->getId() << ";" << l->getFullName() << ";"
                << l->getDob() << ";" << l->getDepartment() << ";" << l->getPapersCount() << "\n";
        }
    }
    cout << "Da luu file.\n";
}

void Management::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string type, id, name, dob, val1, val2;
        getline(ss, type, ';');
        getline(ss, id, ';');
        getline(ss, name, ';');
        getline(ss, dob, ';');

        if (isIdExist(id)) continue;

        Person* p = nullptr;
        if (type == "Student") {
            getline(ss, val1, ';');
            getline(ss, val2, ';');
            p = new Student();
            p->setId(id);
            static_cast<Student*>(p)->setFullName(name);
            static_cast<Student*>(p)->setDob(dob);
            static_cast<Student*>(p)->setClassName(val1);
            static_cast<Student*>(p)->setGpa(stof(val2));
        }
        else if (type == "Lecturer") {
            getline(ss, val1, ';');
            getline(ss, val2, ';');
            p = new Lecturer();
            p->setId(id);
            static_cast<Lecturer*>(p)->setFullName(name);
            static_cast<Lecturer*>(p)->setDob(dob);
            static_cast<Lecturer*>(p)->setDepartment(val1);
            static_cast<Lecturer*>(p)->setPapersCount(stoi(val2));
        }

        if (p) list.push_back(p);
    }
}
