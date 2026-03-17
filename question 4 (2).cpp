#include <iostream>
#include <cstring> 

using namespace std;


class Person {
protected:
    char name[50];
    int id;
    char address[100];
    char phoneNumber[20];
    char email[50];

public:
    Person(const char* n, int i, const char* a, const char* p, const char* e) {
        strcpy(name, n);
        id = i;
        strcpy(address, a);
        strcpy(phoneNumber, p);
        strcpy(email, e);
    }

    virtual void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Address: " << address << endl;
        cout << "Phone: " << phoneNumber << endl;
        cout << "Email: " << email << endl;
    }

    void updateInfo(const char* a, const char* p, const char* e) {
        strcpy(address, a);
        strcpy(phoneNumber, p);
        strcpy(email, e);
    }
};


class Student : public Person {
private:
    char coursesEnrolled[5][30]; 
    int courseCount;
    float GPA;
    int enrollmentYear;

public:
    Student(const char* n, int i, const char* a, const char* p, const char* e,
            const char c[5][30], int count, float g, int year)
        : Person(n, i, a, p, e), courseCount(count), GPA(g), enrollmentYear(year) {
        for (int i = 0; i < count; i++)
            strcpy(coursesEnrolled[i], c[i]);
    }

    void displayInfo() override {
        Person::displayInfo();
        cout << "Enrollment Year: " << enrollmentYear << endl;
        cout << "GPA: " << GPA << endl;
        cout << "Courses Enrolled: ";
        for (int i = 0; i < courseCount; i++)
            cout << coursesEnrolled[i] << " ";
        cout << endl;
    }
};


class Professor : public Person {
private:
    char department[50];
    char coursesTaught[5][30];
    int courseCount;
    double salary;

public:
    Professor(const char* n, int i, const char* a, const char* p, const char* e,
              const char* dept, const char c[5][30], int count, double sal)
        : Person(n, i, a, p, e), courseCount(count), salary(sal) {
        strcpy(department, dept);
        for (int i = 0; i < count; i++)
            strcpy(coursesTaught[i], c[i]);
    }

    void displayInfo() override {
        Person::displayInfo();
        cout << "Department: " << department << endl;
        cout << "Salary: $" << salary << endl;
        cout << "Courses Taught: ";
        for (int i = 0; i < courseCount; i++)
            cout << coursesTaught[i] << " ";
        cout << endl;
    }
};


class Staff : public Person {
private:
    char department[50];
    char position[50];
    double salary;

public:
    Staff(const char* n, int i, const char* a, const char* p, const char* e,
          const char* dept, const char* pos, double sal)
        : Person(n, i, a, p, e), salary(sal) {
        strcpy(department, dept);
        strcpy(position, pos);
    }

    void displayInfo() override {
        Person::displayInfo();
        cout << "Department: " << department << endl;
        cout << "Position: " << position << endl;
        cout << "Salary: $" << salary << endl;
    }
};


int main() {
    
    char studentCourses[5][30] = {"Math", "Physics"};
    Student s1("Alice", 101, "123 Street", "555-1234", "alice@email.com", studentCourses, 2, 3.8, 2022);

    
    char profCourses[5][30] = {"Math", "Chemistry"};
    Professor p1("Dr. Smith", 201, "456 Avenue", "555-5678", "smith@university.com", "Science", profCourses, 2, 50000);

    Staff st1("Bob", 301, "789 Blvd", "555-9012", "bob@university.com", "Admin", "Clerk", 30000);

    cout << "--- Student Info ---" << endl;
    s1.displayInfo();
    cout << "\n--- Professor Info ---" << endl;
    p1.displayInfo();
    cout << "\n--- Staff Info ---" << endl;
    st1.displayInfo();

    return 0;
}