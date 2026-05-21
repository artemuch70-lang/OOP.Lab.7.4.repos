// OOP.Lab.7.4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <map>
#include <iomanip>
#include <Windows.h>

using namespace std;

struct Product {
    double price;
    int quantity;        // Кількість
    string measureUnit;
};

void PrintHeader() {
    cout << string(60, '-') << endl;
    cout << "| " << left << setw(20) << "Назва товару"
        << "| " << setw(10) << "Ціна, грн"
        << "| " << setw(10) << "Кількість"
        << "| " << setw(11) << "Од. виміру" << "|" << endl;
    cout << string(60, '-') << endl;
}

void PrintProductRow(const string& name, const Product& p) {
    cout << "| " << left << setw(20) << name
        << "| " << setw(10) << fixed << setprecision(2) << p.price
        << "| " << setw(10) << p.quantity
        << "| " << setw(11) << p.measureUnit << "|" << endl;
}

void PrintAllProducts(const map<string, Product>& catalog) {
    if (catalog.empty()) {
        cout << "Колекція порожня.\n";
        return;
    }
    PrintHeader();
    for (const auto& item : catalog) {
        PrintProductRow(item.first, item.second);
    }
    cout << string(60, '-') << endl;
}

void AddProduct(map<string, Product>& catalog) {
    string name;
    Product p;

    cout << "\nВведіть назву товару: ";
    cin.ignore();
    getline(cin, name);

    cout << "Введіть ціну (грн): ";
    cin >> p.price;
    cout << "Введіть кількість: ";
    cin >> p.quantity;
    cout << "Введіть одиницю вимірювання (шт, кг, упаковка тощо): ";
    cin >> p.measureUnit;

    catalog[name] = p;
    cout << "Товар успішно додано/оновлено!\n";
}

void SearchByName(const map<string, Product>& catalog) {
    string searchName;
    cout << "\nВведіть назву товару для пошуку: ";
    cin.ignore();
    getline(cin, searchName);

    auto it = catalog.find(searchName);

    if (it != catalog.end()) {
        PrintHeader();
        PrintProductRow(it->first, it->second);
        cout << string(60, '-') << endl;
    }
    else {
        cout << "Товар з назвою \"" << searchName << "\" не знайдено.\n";
    }
}

void SearchByPriceRange(const map<string, Product>& catalog) {
    double minPrice, maxPrice;
    cout << "\nВведіть мінімальну ціну: ";
    cin >> minPrice;
    cout << "Введіть максимальну ціну: ";
    cin >> maxPrice;

    if (minPrice > maxPrice) {
        swap(minPrice, maxPrice);
    }

    bool found = false;
    cout << "\nТовари в діапазоні [" << minPrice << " - " << maxPrice << "] грн:\n";

    for (const auto& item : catalog) {
        if (item.second.price >= minPrice && item.second.price <= maxPrice) {
            if (!found) {
                PrintHeader();
                found = true;
            }
            PrintProductRow(item.first, item.second);
        }
    }

    if (found) {
        cout << string(60, '-') << endl;
    }
    else {
        cout << "У вказаному діапазоні товарів не знайдено.\n";
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    map<string, Product> catalog;

    catalog["Цукор"] = { 35.50, 100, "кг" };
    catalog["Борошно"] = { 28.00, 50, "упаковка 2кг" };
    catalog["Кава"] = { 250.00, 20, "шт" };
    catalog["Чай"] = { 85.00, 45, "пачка" };

    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Переглянути всі товари\n";
        cout << "2. Додати/Оновити товар\n";
        cout << "3. Знайти товар за назвою\n";
        cout << "4. Знайти товари за діапазоном ціни\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: PrintAllProducts(catalog); break;
        case 2: AddProduct(catalog); break;
        case 3: SearchByName(catalog); break;
        case 4: SearchByPriceRange(catalog); break;
        case 0: cout << "Роботу завершено.\n"; break;
        default: cout << "Неправильний вибір.\n"; break;
        }
    } while (choice != 0);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
