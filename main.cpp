#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const string FILE_NAME = "students.txt";

struct Student {
    int roll;
    string name;
    int age;
    string course;
};

// Read one full line from the keyboard. Exit cleanly if input ends.
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return s;
}

// Keep asking until the user types a positive whole number.
int readNumber(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty() && s.size() <= 9 &&
            s.find_first_not_of("0123456789") == string::npos) {
            int n = stoi(s);
            if (n > 0) return n;
        }
        cout << "Please enter a positive number.\n";
    }
}

// Text must not be empty or contain '|', which separates fields in the file.
string readText(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty() && s.find('|') == string::npos) return s;
        cout << "This cannot be empty or contain '|'.\n";
    }
}

// File handling: load all records. Each line is roll|name|age|course
vector<Student> loadStudents() {
    vector<Student> list;
    ifstream in(FILE_NAME);
    string roll, name, age, course;
    while (getline(in, roll, '|') && getline(in, name, '|') &&
           getline(in, age, '|') && getline(in, course)) {
        list.push_back({stoi(roll), name, stoi(age), course});
    }
    return list;
}

// File handling: write all records back to the file.
void saveStudents(const vector<Student>& list) {
    ofstream out(FILE_NAME);
    if (!out) {
        cout << "Error: could not save to " << FILE_NAME << "\n";
        return;
    }
    for (const Student& s : list)
        out << s.roll << '|' << s.name << '|' << s.age << '|' << s.course << '\n';
}

// Position of a student in the list, or -1 if not found.
int findStudent(const vector<Student>& list, int roll) {
    for (size_t i = 0; i < list.size(); i++)
        if (list[i].roll == roll) return static_cast<int>(i);
    return -1;
}

void addStudent(vector<Student>& list) {
    Student s;
    s.roll = readNumber("Roll number: ");
    if (findStudent(list, s.roll) != -1) {
        cout << "A student with this roll number already exists.\n";
        return;
    }
    s.name = readText("Name: ");
    s.age = readNumber("Age: ");
    s.course = readText("Course: ");
    list.push_back(s);
    saveStudents(list);
    cout << "Student added.\n";
}

void displayStudents(const vector<Student>& list) {
    if (list.empty()) {
        cout << "No records found.\n";
        return;
    }
    for (const Student& s : list)
        cout << "Roll: " << s.roll << " | Name: " << s.name
             << " | Age: " << s.age << " | Course: " << s.course << "\n";
}

void updateStudent(vector<Student>& list) {
    int i = findStudent(list, readNumber("Roll number to update: "));
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    list[i].name = readText("New name: ");
    list[i].age = readNumber("New age: ");
    list[i].course = readText("New course: ");
    saveStudents(list);
    cout << "Student updated.\n";
}

void deleteStudent(vector<Student>& list) {
    int i = findStudent(list, readNumber("Roll number to delete: "));
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    list.erase(list.begin() + i);
    saveStudents(list);
    cout << "Student deleted.\n";
}

int main() {
    vector<Student> students = loadStudents();

    while (true) {
        cout << "\n===== Student Management System =====\n"
             << "1. Add student\n"
             << "2. Display students\n"
             << "3. Update student\n"
             << "4. Delete student\n"
             << "5. Exit\n";

        string choice = readLine("Enter your choice: ");

        if (choice == "1") addStudent(students);
        else if (choice == "2") displayStudents(students);
        else if (choice == "3") updateStudent(students);
        else if (choice == "4") deleteStudent(students);
        else if (choice == "5") break;
        else cout << "Invalid choice. Enter 1 to 5.\n";
    }

    cout << "Goodbye!\n";
    return 0;
}