#include <iostream>
#include "Management.h"

using namespace std;

int main() {
    Management app;
    app.loadFromFile("data.txt");

    string choice;
    do {
        cout << "\n=== MENU QUAN LY ===\n";
        cout << "1. Them moi\n2. Hien thi danh sach\n3. Tim kiem theo ID\n";
        cout << "4. Xoa theo ID\n5. Cap nhat theo ID\n6. Sap xep theo ten\n";
        cout << "7. Tong so tien thuong\n8. Luu va Thoat\nChon: ";
        getline(cin, choice);

        if (choice == "1") app.addPerson();
        else if (choice == "2") app.displayAll();
        else if (choice == "3") app.searchById();
        else if (choice == "4") app.deleteById();
        else if (choice == "5") app.updateById();
        else if (choice == "6") app.sortByName();
        else if (choice == "7") app.calculateTotalReward();
        else if (choice == "8") {
            app.saveToFile("data.txt");
            cout << "Thoat chuong trinh.\n";
            break;
        }
        else cout << "Lua chon khong hop le!\n";

    } while (true);

    return 0;
}
