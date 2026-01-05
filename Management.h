#ifndef MANAGEMENT_H
#define MANAGEMENT_H

#include <vector>
#include <string>
#include "Person.h"

class Management {
private:
    std::vector<Person*> list;

    bool isIdExist(const std::string& id) const;

public:
    Management() {}
    ~Management();

    void addPerson();
    void displayAll() const;
    void searchById() const;
    void deleteById();
    void updateById();
    void sortByName();
    void calculateTotalReward() const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif
