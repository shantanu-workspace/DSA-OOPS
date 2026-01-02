#include <iostream>
#include <string>
using namespace std;

// ==========================================
// 1. THE PARENT CLASS (Base Class)
// ==========================================
class Employee {
private:
    // PRIVATE: Only 'Employee' can access this. 
    // Even 'Developer' cannot touch this directly.
    double salary; 

protected:
    // PROTECTED: 'Employee' AND its children (Developer) can access this.
    // Outsiders (main function) cannot see it.
    int employeeID;

public:
    // PUBLIC: Everyone can access this.
    string name;

    // Constructor to initialize the Parent
    Employee(string empName, int id, double empSalary) {
        name = empName;
        employeeID = id;
        salary = empSalary;
    }

    // A Public method to allow safe access to private salary
    double getSalary() {
        return salary;
    }

    void introduce() {
        cout << "Hi, I am " << name << ". (ID: " << employeeID << ")" << endl;
    }
};

// ==========================================
// 2. THE CHILD CLASS (Derived Class)
// ==========================================
class Developer : public Employee {
public:
    string mainLanguage;

    // Constructor for the Child
    // Note: We must pass arguments up to the Parent Constructor first!
    Developer(string devName, int devId, double devSalary, string language) 
        : Employee(devName, devId, devSalary) // <--- Calling Parent Constructor
    {
        mainLanguage = language;
    }

    void code() {
        cout << name << " is coding in " << mainLanguage << "..." << endl;
    }

    // Demonstrating Access Rights
    void showDetails() {
        // ACCESSING PUBLIC (From Parent) -> OK
        cout << "Name: " << name << endl; 
        
        // ACCESSING PROTECTED (From Parent) -> OK (Because I am a Child)
        cout << "ID: " << employeeID << endl;

        // ACCESSING PRIVATE (From Parent) -> ERROR!
        // cout << "Salary: " << salary << endl; // <--- This would crash the compiler!
        
        // ACCESSING PRIVATE via PUBLIC METHOD -> OK
        cout << "Salary: $" << getSalary() << " (Accessed via public getter)" << endl;
    }
};

// ==========================================
// 3. THE EXECUTION
// ==========================================
int main() {
    // //Instantiate the parent class
    // Employee emp("Manoj", 100, 160000);
    // cout << "\n--- Parent Class ---" << endl;
    // cout << "--- Standard Actions ---" << endl;
    // emp.introduce();
    // cout << "Salary (Manager): Rs" << emp.getSalary() << endl;

    // Instantiate a Child Object
    Developer dev("Alice", 101, 85000, "C++");
    
    cout << "\n--- Child Class ---" << endl;
    cout << "--- Standard Actions ---" << endl;
    
    Developer dev2 = dev;
    dev2.name = "Rohit Sharma";
    
    dev.introduce(); // Inherited from Employee

    return 0;
}