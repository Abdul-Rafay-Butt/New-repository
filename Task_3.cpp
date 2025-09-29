#include <iostream>
#include <fstream>

using namespace std;

class Record {
public:
    virtual void input() = 0;
    virtual void display() = 0;
    virtual void saveToFile(ofstream& out) = 0;
    virtual ~Record() {}
};

class StudentRecord : public Record {
    char name[50];
    int rollNo;
    int marks;

public:
    void input() override {
        cout << "Enter Student Name: ";
        cin.getline(name, 50);
        cout << "Enter Roll Number: ";
        cin >> rollNo;
        cout << "Enter Marks: ";
        cin >> marks;
        cin.ignore();
    }

    void display() override {
        cout << "Student Name: " << name << endl;
        cout << "Roll Number: " << rollNo << endl;
        cout << "Marks: " << marks << endl;
    }

    void saveToFile(ofstream& out) override {
        out << "StudentRecord\n";
        out << name << "\n";
        out << rollNo << "\n";
        out << marks << "\n";
    }
};

class EmployeeRecord : public Record {
    char name[50];
    int id;
    double salary;

public:
    void input() override {
        cout << "Enter Employee Name: ";
        cin.getline(name, 50);
        cout << "Enter Employee ID: ";
        cin >> id;
        cout << "Enter Salary: ";
        cin >> salary;
        cin.ignore();
    }

    void display() override {
        cout << "Employee Name: " << name << endl;
        cout << "Employee ID: " << id << endl;
        cout << "Salary: " << salary << endl;
    }

    void saveToFile(ofstream& out) override {
        out << "EmployeeRecord\n";
        out << name << "\n";
        out << id << "\n";
        out << salary << "\n";
    }
};

int main() {
    const int n = 2;
    Record* records[n];

    cout << "Input for StudentRecord:\n";
    records[0] = new StudentRecord();
    records[0]->input();

    cout << "\nInput for EmployeeRecord:\n";
    records[1] = new EmployeeRecord();
    records[1]->input();

    cout << "\nDisplaying Records:\n";
    for (int i = 0; i < n; i++) {
        records[i]->display();
        cout << endl;
    }

    ofstream outFile("records.txt");
    if (!outFile) {
        cerr << "Error opening file for writing." << endl;
        return 1;
    }

    for (int i = 0; i < n; i++) {
        records[i]->saveToFile(outFile);
    }

    outFile.close();

    for (int i = 0; i < n; i++) {
        delete records[i];
    }

    cout << "Records saved to 'records.txt'." << endl;

    return 0;
}
