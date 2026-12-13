// Student Record System - CBS OOPs Assignment
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Base class: general details of any person
class Person {
protected:                      // accessible in derived classes only
    string name;
public:
    Person(string n = "") : name(n) {}                       // constructor
    virtual void show() const {                              // virtual -> can be overridden
        cout << "Name: " << name;
    }
    virtual ~Person() {}
};

// Derived class: a Student is a Person with enrollment number and marks
class Student : public Person {
private:                        // encapsulation: data hidden from outside
    string enrollNo;
    float marks[3];             // marks in 3 subjects (out of 100 each)
public:
    Student(string e, string n, float m1, float m2, float m3) : Person(n), enrollNo(e) {
        marks[0] = m1; marks[1] = m2; marks[2] = m3;
    }
    string getEnrollNo() const { return enrollNo; }          // controlled access
    float percentage() const { return (marks[0] + marks[1] + marks[2]) / 3; }
    char grade() const {                                     // grade from percentage
        float p = percentage();
        if (p >= 90) return 'A';
        if (p >= 75) return 'B';
        if (p >= 60) return 'C';
        if (p >= 40) return 'D';
        return 'F';
    }
    void show() const override {                             // function overriding
        Person::show();
        cout << ", Enrollment No: " << enrollNo
             << ", Percentage: " << percentage() << "%, Grade: " << grade() << endl;
    }
};

// StudentRecord class hides the student list (data abstraction)
class StudentRecord {
    vector<Student> students;
public:
    void addStudent() {
        string e, n; float m1, m2, m3;
        cout << "Enter enrollment number: "; cin >> e;
        for (const Student &s : students)                    // avoid duplicates
            if (s.getEnrollNo() == e) { cout << "Enrollment number already exists!\n"; return; }
        cout << "Enter name: ";              cin.ignore(); getline(cin, n);
        cout << "Enter marks in 3 subjects: "; cin >> m1 >> m2 >> m3;
        students.push_back(Student(e, n, m1, m2, m3));       // create object
        cout << "Student added successfully.\n";
    }
    void displayAll() const {
        if (students.empty()) { cout << "No records found.\n"; return; }
        for (const Student &s : students) {
            const Person &ref = s;     // base reference -> Student::show() runs (polymorphism)
            ref.show();
        }
    }
    void searchStudent() const {
        string e; cout << "Enter enrollment number to search: "; cin >> e;
        for (const Student &s : students)
            if (s.getEnrollNo() == e) { cout << "Student found:\n"; s.show(); return; }
        cout << "Student not found.\n";
    }
};

int main() {
    StudentRecord sr;
    int choice;
    do {
        cout << "\n--- Student Record System ---\n"
             << "1. Add Student\n2. Display All Students\n3. Search Student by Enrollment No\n4. Exit\n"
             << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: sr.addStudent();    break;
            case 2: sr.displayAll();    break;
            case 3: sr.searchStudent(); break;
            case 4: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
    return 0;
}
