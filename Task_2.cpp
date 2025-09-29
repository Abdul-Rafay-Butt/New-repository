#include <iostream>
using namespace std;

int intSqrt(int n) {
    int i = 1;
    while (i * i <= n) i++;
    return i - 1;
}

class Shape {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual ~Shape() {}
};

class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r) : radius(r) {}
    double area() const override {
        
        return 3.14159 * radius * radius;
    }
    double perimeter() const override {
        return 2 * 3.14159 * radius;
    }
};

class Rectangle : public Shape {
private:
    double length, width;
public:
    Rectangle(double l, double w) : length(l), width(w) {}
    double area() const override {
        return length * width;
    }
    double perimeter() const override {
        return 2 * (length + width);
    }
};

class Triangle : public Shape {
private:
    double a, b, c; 
public:
    Triangle(double side1, double side2, double side3) : a(side1), b(side2), c(side3) {}
    double area() const override {
        double s = (a + b + c) / 2;
        return intSqrt(s * (s - a) * (s - b) * (s - c));
        //return 0;
    }
    double perimeter() const override {
        return a + b + c;
    }
};

class BankAccount {
protected:
    double balance;
    char accountNumber[20];
public:
    BankAccount(const char* accNo, double bal = 0) : balance(bal) {
        int i;
        for (i = 0; accNo[i] != '\0' && i < 19; i++) {
            accountNumber[i] = accNo[i];
        }
        accountNumber[i] = '\0';
    }
    virtual void deposit(double amount) = 0;
    virtual bool withdraw(double amount) = 0;
    virtual void display() const = 0;
    virtual ~BankAccount() {}
};

class SavingsAccount : public BankAccount {
private:
    double interestRate; 
public:
    SavingsAccount(const char* accNo, double bal, double rate) : BankAccount(accNo, bal), interestRate(rate) {}
    void deposit(double amount) override {
        balance += amount;
        balance += balance * interestRate;
    }
    bool withdraw(double amount) override {
        if (amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    }
    void display() const override {
        cout << "Savings Account #" << accountNumber << ", Balance: $" << balance
            << ", Interest Rate: " << interestRate * 100 << "%" << endl;
    }
};

class CurrentAccount : public BankAccount {
private:
    double overdraftLimit;
public:
    CurrentAccount(const char* accNo, double bal, double overdraft) : BankAccount(accNo, bal), overdraftLimit(overdraft) {}
    void deposit(double amount) override {
        balance += amount;
    }
    bool withdraw(double amount) override {
        if (amount <= balance + overdraftLimit) {
            balance -= amount;
            return true;
        }
        return false;
    }
    void display() const override {
        cout << "Current Account #" << accountNumber << ", Balance: $" << balance
            << ", Overdraft Limit: $" << overdraftLimit << endl;
    }
};

class Student {
protected:
    char name[50];
    int rollNo;
public:
    Student() : rollNo(0) {
        name[0] = '\0';
    }
    virtual void input() = 0;
    virtual void display() const = 0;
    virtual ~Student() {}
};

class Undergraduate : public Student {
private:
    char major[30];
public:
    Undergraduate() {
        major[0] = '\0';
    }
    void input() override {
        cout << "Enter Undergraduate Name: ";
        cin.getline(name, 50);
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore(); 
        cout << "Enter Major: ";
        cin.getline(major, 30);
    }
    void display() const override {
        cout << "Undergraduate Student: " << name << ", Roll No: " << rollNo << ", Major: " << major << endl;
    }
};

class Graduate : public Student {
private:
    char researchTopic[50];
public:
    Graduate() {
        researchTopic[0] = '\0';
    }
    void input() override {
        cout << "Enter Graduate Name: ";
        cin.getline(name, 50);
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore(); 
        cout << "Enter Research Topic: ";
        cin.getline(researchTopic, 50);
    }
    void display() const override {
        cout << "Graduate Student: " << name << ", Roll No: " << rollNo << ", Research Topic: " << researchTopic << endl;
    }
};

int main() {
    Shape* shapes[3];
    shapes[0] = new Circle(5.0);
    shapes[1] = new Rectangle(4.0, 6.0);
    shapes[2] = new Triangle(3.0, 4.0, 5.0);

    cout << "Shapes:\n";
    for (int i = 0; i < 3; i++) {
        cout << "Area: " << shapes[i]->area() << ", Perimeter: " << shapes[i]->perimeter() << endl;
    }
    for (int i = 0; i < 3; i++) delete shapes[i];

    BankAccount* accounts[2];
    accounts[0] = new SavingsAccount("SA123", 1000.0, 0.05);
    accounts[1] = new CurrentAccount("CA456", 500.0, 200.0);

    cout << "\nBank Accounts:\n";
    accounts[0]->deposit(500);
    accounts[0]->withdraw(200);
    accounts[0]->display();

    accounts[1]->deposit(300);
    if (accounts[1]->withdraw(900)) cout << "Withdrawal successful.\n";
    else cout << "Withdrawal failed: insufficient funds.\n";
    accounts[1]->display();

    for (int i = 0; i < 2; i++) delete accounts[i];

    Student* students[2];
    students[0] = new Undergraduate();
    students[1] = new Graduate();

    cout << "\nEnter details for Undergraduate student:\n";
    students[0]->input();

    cout << "\nEnter details for Graduate student:\n";
    students[1]->input();

    cout << "\nStudent Records:\n";
    students[0]->display();
    students[1]->display();

    for (int i = 0; i < 2; i++) delete students[i];

    return 0;
}
