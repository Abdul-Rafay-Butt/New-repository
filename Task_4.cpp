#include <iostream>
#include <vector>
using namespace std;

void myStrCopy(char* dest, const char* src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

class LibraryItem {
protected:
    char title[100];
    char author[100];
    int id;

public:
    LibraryItem(const char* t, const char* a, int i) : id(i) {
        myStrCopy(title, t, sizeof(title));
        myStrCopy(author, a, sizeof(author));
    }

    virtual void borrow() = 0;
    virtual void returnItem() = 0;
    virtual ~LibraryItem() {}
};

class Book : public LibraryItem {
public:
    Book(const char* t, const char* a, int i) : LibraryItem(t, a, i) {}

    void borrow() override {
        cout << "Book borrowed: " << title << " by " << author << endl;
    }

    void returnItem() override {
        cout << "Book returned: " << title << endl;
    }
};

class Journal : public LibraryItem {
public:
    Journal(const char* t, const char* a, int i) : LibraryItem(t, a, i) {}

    void borrow() override {
        cout << "Journal borrowed: " << title << " by " << author << endl;
    }

    void returnItem() override {
        cout << "Journal returned: " << title << endl;
    }
};

class Employee {
protected:
    char name[100];
    int id;
    float basicSalary;

public:
    Employee(const char* n, int i, float s) : id(i), basicSalary(s) {
        myStrCopy(name, n, sizeof(name));
    }

    virtual float calculateSalary() = 0;
    virtual void display() = 0;
    virtual ~Employee() {}
};

class FullTimeEmployee : public Employee {
public:
    FullTimeEmployee(const char* n, int i, float s) : Employee(n, i, s) {}

    float calculateSalary() override {
        return basicSalary + 0.3f * basicSalary;
    }

    void display() override {
        cout << "Full-Time Employee: " << name
            << ", ID: " << id
            << ", Salary: " << calculateSalary() << endl;
    }
};

class PartTimeEmployee : public Employee {
public:
    PartTimeEmployee(const char* n, int i, float s) : Employee(n, i, s) {}

    float calculateSalary() override {
        return basicSalary;
    }

    void display() override {
        cout << "Part-Time Employee: " << name
            << ", ID: " << id
            << ", Salary: " << calculateSalary() << endl;
    }
};

int main() {
    vector<LibraryItem*> library;
    library.push_back(new Book("The Alchemist", "Paulo Coelho", 101));
    library.push_back(new Journal("Science Today", "Dr. Smith", 202));

    cout << "\n--- Library System ---\n";
    for (LibraryItem* item : library) {
        item->borrow();
        item->returnItem();
    }

    vector<Employee*> employees;
    employees.push_back(new FullTimeEmployee("Alice", 1, 50000));
    employees.push_back(new PartTimeEmployee("Bob", 2, 20000));

    cout << "\n--- Employee Management System ---\n";
    for (Employee* emp : employees) {
        emp->display();
    }

    for (LibraryItem* item : library) delete item;
    for (Employee* emp : employees) delete emp;

    return 0;
}
