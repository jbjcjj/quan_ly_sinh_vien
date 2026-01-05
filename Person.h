#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>

using namespace std;

class Person {
protected:
    string id;
    string fullName;
    string dob;

public:
    virtual ~Person() {}

    string getId() const { return id; }
    void setId(const string& newId) { id = newId; }

    string getFullName() const { return fullName; }
    void setFullName(const string& newName) { fullName = newName; }

    string getDob() const { return dob; }
    void setDob(const string& newDob) { dob = newDob; }

    virtual void displayBase() const {
        cout << "ID: " << id << endl;
        cout << "Ten: " << fullName << endl;
        cout << "Ngay sinh: " << dob << endl;
    }

    virtual void input() = 0;
    virtual void displayInfo() const = 0;
    virtual long calculateReward() const = 0;
};

class Student : public Person {
private:
    float gpa;
    string className;

public:
    Student() : gpa(0) {}

    void setGpa(float val) { gpa = val; }
    float getGpa() const { return gpa; }

    void setClassName(const string& cls) { className = cls; }
    string getClassName() const { return className; }

    void input() override {
        string temp;

        do {
            cout << "Nhap ten: ";
            getline(cin, fullName);
            if (fullName.empty()) cout << "Ten khong duoc bo trong.\n";
        } while (fullName.empty());

        do {
            cout << "Nhap ngay sinh (dd/mm/yyyy): ";
            getline(cin, dob);
            if (dob.empty()) cout << "Ngay sinh khong duoc bo trong.\n";
        } while (dob.empty());

        do {
            cout << "Nhap lop: ";
            getline(cin, className);
            if (className.empty()) cout << "Lop khong duoc bo trong.\n";
        } while (className.empty());

        do {
            cout << "Nhap GPA: ";
            getline(cin, temp);
            try { gpa = stof(temp); }
            catch (...) { gpa = -1; }
            if (gpa < 0 || gpa > 4) cout << "GPA khong hop le (0-4).\n";
        } while (gpa < 0 || gpa > 4);
    }

    void displayInfo() const override {
        displayBase();
        cout << "Lop: " << className << endl;
        cout << "GPA: " << gpa << endl;
        cout << "Thuong: " << calculateReward() << endl;
    }

    long calculateReward() const override {
        if (gpa > 3.6) return 5000000;
        if (gpa > 3.2) return 3000000;
        return 0;
    }
};

class Lecturer : public Person {
private:
    string department;
    int papersCount;

public:
    Lecturer() : papersCount(0) {}

    void setDepartment(const string& dep) { department = dep; }
    string getDepartment() const { return department; }

    void setPapersCount(int count) { papersCount = count; }
    int getPapersCount() const { return papersCount; }

    void input() override {
        string temp;

        do {
            cout << "Nhap ten: ";
            getline(cin, fullName);
            if (fullName.empty()) cout << "Ten khong duoc bo trong.\n";
        } while (fullName.empty());

        do {
            cout << "Nhap ngay sinh (dd/mm/yyyy): ";
            getline(cin, dob);
            if (dob.empty()) cout << "Ngay sinh khong duoc bo trong.\n";
        } while (dob.empty());

        do {
            cout << "Nhap phong ban: ";
            getline(cin, department);
            if (department.empty()) cout << "Phong ban khong duoc bo trong.\n";
        } while (department.empty());

        do {
            cout << "Nhap so bai bao: ";
            getline(cin, temp);
            try { papersCount = stoi(temp); }
            catch (...) { papersCount = -1; }
            if (papersCount < 0) cout << "So bai bao khong hop le.\n";
        } while (papersCount < 0);
    }

    void displayInfo() const override {
        displayBase();
        cout << "Phong ban: " << department << endl;
        cout << "So bai bao: " << papersCount << endl;
        cout << "Thuong: " << calculateReward() << endl;
    }

    long calculateReward() const override {
        return papersCount * 2000000;
    }
};

#endif
