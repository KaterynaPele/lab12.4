#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Структура для зберігання інформації про товар
struct Price {
    char product[50];
    char shop[50];
    double cost;
};

// --- Функції ---
void inputData(const string& filename);
void sortData(const string& filename);
void showShopProducts(const string& filename, const string& shopName);
int countRecords(const string& filename);
void swapRecords(fstream& file, int i, int j);
Price readRecord(fstream& file, int index);
void writeRecord(fstream& file, int index, const Price& record);
int compareProduct(const Price& a, const Price& b);

int main() {
    string filename;
    int choice;

    cout << "Enter file name: ";
    cin >> filename;

    do {
        cout << "\nMenu:\n";
        cout << "1. Input data into file\n";
        cout << "2. Sort records by product name\n";
        cout << "3. Show products in a specific shop\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        while (cin.fail() || choice < 1 || choice > 4) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter choice again: ";
            cin >> choice;
        }

        cin.ignore(); // очищаємо буфер після числового вводу

        switch (choice) {
        case 1:
            inputData(filename);
            break;
        case 2:
            sortData(filename);
            cout << "Records sorted successfully.\n";
            break;
        case 3: {
            string shopName;
            cout << "Enter shop name: ";
            getline(cin, shopName);
            showShopProducts(filename, shopName);
            break;
        }
        case 4:
            cout << "Exiting program.\n";
            break;
        }

    } while (choice != 4);

    return 0;
}

// --- Реалізація функцій ---

void inputData(const string& filename) {
    ofstream fout(filename, ios::binary | ios::app);
    if (!fout) {
        cout << "Error opening file for writing!\n";
        return;
    }

    char more = 'y';
    while (more == 'y' || more == 'Y') {
        Price p;
        cout << "Enter product name: ";
        cin.getline(p.product, 50);
        cout << "Enter shop name: ";
        cin.getline(p.shop, 50);

        cout << "Enter cost: ";
        cin >> p.cost;
        while (cin.fail() || p.cost < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter cost again: ";
            cin >> p.cost;
        }
        cin.ignore();

        fout.write((char*)&p, sizeof(Price));

        cout << "Add another record? (y/n): ";
        cin >> more;
        cin.ignore();
    }

    fout.close();
}

int countRecords(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;
    fin.seekg(0, ios::end);
    int count = fin.tellg() / sizeof(Price);
    fin.close();
    return count;
}

Price readRecord(fstream& file, int index) {
    Price p;
    file.seekg(index * sizeof(Price), ios::beg);
    file.read((char*)&p, sizeof(Price));
    return p;
}

void writeRecord(fstream& file, int index, const Price& record) {
    file.seekp(index * sizeof(Price), ios::beg);
    file.write((char*)&record, sizeof(Price));
}

void swapRecords(fstream& file, int i, int j) {
    Price a = readRecord(file, i);
    Price b = readRecord(file, j);
    writeRecord(file, i, b);
    writeRecord(file, j, a);
}

int compareProduct(const Price& a, const Price& b) {
    return strcmp(a.product, b.product);
}

void sortData(const string& filename) {
    fstream file(filename, ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    int n = countRecords(filename);
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            Price a = readRecord(file, i);
            Price b = readRecord(file, j);
            if (compareProduct(a, b) > 0) {
                swapRecords(file, i, j);
            }
        }
    }

    file.close();
}

void showShopProducts(const string& filename, const string& shopName) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error opening file!\n";
        return;
    }

    Price p;
    bool found = false;
    while (fin.read((char*)&p, sizeof(Price))) {
        if (shopName == string(p.shop)) {
            cout << left << setw(20) << p.product
                << setw(20) << p.shop
                << setw(10) << p.cost << " UAH\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No products found for shop: " << shopName << endl;
    }

    fin.close();
}