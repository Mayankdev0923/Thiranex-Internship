#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct Student {
    int id;
    string name;
    string email;
    float gpa;
};

void saveFile(vector<Student> &s) {
    ofstream f("students.txt");
    for (auto &st : s) {
        f << st.id << "," << st.name << "," << st.email << "," << st.gpa << "\n";
    }
    f.close();
}

void loadFile(vector<Student> &s) {
    ifstream f("students.txt");
    int id;
    string name, email;
    float gpa;
    char comma;
    
    while (f >> id >> comma) {
        getline(f, name, ',');
        getline(f, email, ',');
        f >> gpa;
        f.ignore();
        s.push_back({id, name, email, gpa});
    }
    f.close();
}

void addStudent(vector<Student> &s) {
    Student st;
    cout << "Roll No: "; cin >> st.id;
    cin.ignore();
    cout << "Name: "; getline(cin, st.name);
    cout << "Email: "; getline(cin, st.email);
    cout << "GPA: "; cin >> st.gpa;
    
    s.push_back(st);
    saveFile(s);
    cout << "Added!\n";
}

void display(vector<Student> &s) {
    if (s.empty()) {
        cout << "No students found!\n";
        return;
    }
    for (auto &st : s) {
        cout << st.id << " | " << st.name << " | " << st.email << " | " << st.gpa << "\n";
    }
}

void search(vector<Student> &s) {
    int id;
    cout << "Enter Roll No: "; cin >> id;
    
    for (auto &st : s) {
        if (st.id == id) {
            cout << "ID: " << st.id << "\nName: " << st.name 
                 << "\nEmail: " << st.email << "\nGPA: " << st.gpa << "\n";
            return;
        }
    }
    cout << "Not found!\n";
}

void update(vector<Student> &s) {
    int id;
    cout << "Enter Roll No: "; cin >> id;
    cin.ignore();
    
    for (auto &st : s) {
        if (st.id == id) {
            cout << "New Name: "; getline(cin, st.name);
            cout << "New Email: "; getline(cin, st.email);
            cout << "New GPA: "; cin >> st.gpa;
            saveFile(s);
            cout << "Updated!\n";
            return;
        }
    }
    cout << "Not found!\n";
}

void deleteStudent(vector<Student> &s) {
    int id;
    cout << "Enter Roll No: "; cin >> id;
    
    for (int i = 0; i < s.size(); i++) {
        if (s[i].id == id) {
            s.erase(s.begin() + i);
            saveFile(s);
            cout << "Deleted!\n";
            return;
        }
    }
    cout << "Not found!\n";
}

int main() {
    vector<Student> students;
    loadFile(students);
    
    int choice;
    cout << "Student Management System\n";
    
    while (true) {
        cout << "\n1. Add\n2. Display\n3. Search\n4. Update\n5. Delete\n6. Exit\nChoice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: addStudent(students); break;
            case 2: display(students); break;
            case 3: search(students); break;
            case 4: update(students); break;
            case 5: deleteStudent(students); break;
            case 6: return 0;
            default: cout << "Invalid!\n";
        }
    }
