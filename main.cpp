#include <iostream>
#include <vector>
#include <fstream>
using namespace std;
class Student {
private:
    string regNo;
    string name;
    int cat1, cat2, fat;
    float total, average;
    char grade;
public:
    Student(string r, string n, int c1, int c2, int f) {
        regNo = r;
        name = n;
        cat1 = c1;
        cat2 = c2;
        fat = f;
    }
    void input() {
    cout << "Enter RegNo: ";
    cin >> regNo;
    cout<<regNo<<endl;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);
    cout<<name<<endl;
    do {
        cout << "Enter CAT1 (out of 50): ";
        cin >> cat1;
        cout<<cat1<<endl;
    } while(cat1 < 0 || cat1 > 50);
    do {
        cout << "Enter CAT2 (out of 50): ";
        cin >> cat2;
        cout<<cat2<<endl;
    } while(cat2 < 0 || cat2 > 50);
    do {
        cout << "Enter FAT (out of 100): ";
        cin >> fat;
        cout<<fat<<endl;
    } while(fat < 0 || fat > 100);
}
    void compute() {
    total = cat1 + cat2 + fat;       
    average = (total / 200.0) * 100; 
    if(average >= 85) grade = 'A';
    else if(average >= 70) grade = 'B';
    else if(average >= 50) grade = 'C';
    else grade = 'F';
}
    void display() {
    cout << "\nRegNo: " << regNo;
    cout << "\nName: " << name;
    cout << "\nCAT1: " << cat1;
    cout << "\nCAT2: " << cat2;
    cout << "\nFAT: " << fat;
    cout << "\nTotal (out of 200): " << total;
    cout << "\nAverage (%): " << average;
    cout << "\nGrade: " << grade << endl;
}
void updateMarks(int c1, int c2, int f) {
    cat1 = c1;
    cat2 = c2;
    fat = f;
    compute();
}
float getTotal() {
    return total;
}
char getGrade() {
    return grade;
}
string getRegNo() {
    return regNo;
}
void writeToFile(ofstream &file) {
    file << regNo << endl;
    file << name << endl;
    file << cat1 << " " << cat2 << " " << fat << endl;
}
void readFromFile(ifstream &file) {
    getline(file, regNo);
    getline(file, name);
    file >> cat1 >> cat2 >> fat;
    file.ignore();
    compute();
}
Student() {}
};
class StudentManager {
private:
    vector<Student> students;
public:
    void addStudent();
    void displayAll();
    void searchStudent();
    void updateStudent();
    void deleteStudent();
    void showTopper();
    void classStats();
    void gradeDistribution();
    void saveToFile();
    void loadFromFile();
};
void StudentManager::addStudent() {
    Student s;
    string reg;
    cout << "Enter RegNo: ";
    cin >> reg;
    cout<<reg<<endl;
    for(auto &st : students) {
        if(st.getRegNo() == reg) {
            cout << "Duplicate RegNo! Cannot add.\n";
            return;
        }
    }
    cin.ignore();
    string name;
    int cat1, cat2, fat;
    cout << "Enter Name: ";
    getline(cin, name);
    cout<<name<<endl;
    do {
        cout << "Enter CAT1 (out of 50): ";
        cin >> cat1;
        cout<<cat1<<endl;
    } while(cat1 < 0 || cat1 > 50);
    do {
        cout << "Enter CAT2 (out of 50): ";
        cin >> cat2;
        cout<<cat2<<endl;
    } while(cat2 < 0 || cat2 > 50);
    do {
        cout << "Enter FAT (out of 100): ";
        cin >> fat;
        cout<<fat<<endl;
    } while(fat < 0 || fat > 100);
    s = Student(reg, name, cat1, cat2, fat);
    s.compute();
    students.push_back(s);
    cout << "Student added successfully!\n";
}
void StudentManager::displayAll() {
    if(students.empty()) {
        cout << "No records found!\n";
        return;
    }
    for(auto &s : students) {
        s.display();
        cout << "----------------------\n";
    }
}
void StudentManager::searchStudent() {
    string reg;
    cout << "Enter RegNo to search: ";
    cin >> reg;
    cout<<reg<<endl;
    if(cin.fail()) {
        cin.clear();              
        cin.ignore(1000, '\n');  
        cout << "Invalid input!\n";
        return;
    }
    bool found = false;
    for(auto &s : students) {
        if(s.getRegNo() == reg) {
            cout << "\nStudent Found:\n";
            s.display();
            found = true;
            break;
        }
    }
    if(!found) {
        cout << "Student not found!\n";
    }
}
void StudentManager::updateStudent() {
    string reg;
    cout << "Enter RegNo to update: ";
    cin >> reg;
    cout<<reg<<endl;
    for(auto &s : students) {
        if(s.getRegNo() == reg) {
            int c1, c2, f;
            do {
                cout << "Enter CAT1 (out of 50): ";
                cin >> c1;
                cout<<c1<<endl;
            } while(c1 < 0 || c1 > 50);
            do {
                cout << "Enter CAT2 (out of 50): ";
                cin >> c2;
                cout<<c2<<endl;
            } while(c2 < 0 || c2 > 50);
            do {
                cout << "Enter FAT (out of 100): ";
                cin >> f;
                cout<<f<<endl;
            } while(f < 0 || f > 100);
            s.updateMarks(c1, c2, f);
            cout << "Student updated successfully!\n";
            return;
        }
    }
    cout << "Student not found!\n";
}
void StudentManager::deleteStudent() {
    string reg;
    cout << "Enter RegNo to delete: ";
    cin >> reg;
    cout<<reg<<endl;
    for(int i = 0; i < students.size(); i++) {
        if(students[i].getRegNo() == reg) {
            char confirm;
            cout << "Are you sure you want to delete? (y/n): ";
            cin >> confirm;
            cout<<confirm<<endl;
            if(confirm == 'y' || confirm == 'Y') {
                students.erase(students.begin() + i);
                cout << "Student deleted successfully!\n";
            } else {
                cout << "Deletion cancelled.\n";
            }
            return;
        }
    }
    cout << "Student not found!\n";
}
void StudentManager::showTopper() {
    if(students.empty()) {
        cout << "No records available!\n";
        return;
    }
    float maxTotal = students[0].getTotal();
    for(auto &s : students) {
        if(s.getTotal() > maxTotal) {
            maxTotal = s.getTotal();
        }
    }
    cout << "\nTopper(s):\n";
    for(auto &s : students) {
        if(s.getTotal() == maxTotal) {
            s.display();
        }
    }
}
void StudentManager::classStats() {
    if(students.empty()) {
        cout << "No records available!\n";
        return;
    }
    float sum = 0;
    float highest = students[0].getTotal();
    float lowest = students[0].getTotal();
    for(auto &s : students) {
        float t = s.getTotal();
        sum += t;
        if(t > highest) highest = t;
        if(t < lowest) lowest = t;
    }
    cout << "\nClass Statistics:\n";
    cout << "Highest Total: " << highest << endl;
    cout << "Lowest Total: " << lowest << endl;
    cout << "Average Total: " << sum / students.size() << endl;
}
void StudentManager::gradeDistribution() {
    int A=0, B=0, C=0, F=0;
    for(auto &s : students) {
        char g = s.getGrade();
        if(g == 'A') A++;
        else if(g == 'B') B++;
        else if(g == 'C') C++;
        else F++;
    }
    cout << "\nGrade Distribution:\n";
    cout << "A: " << A << endl;
    cout << "B: " << B << endl;
    cout << "C: " << C << endl;
    cout << "F: " << F << endl;
}
void StudentManager::saveToFile() {
    ofstream file("students.txt");
    for(auto &s : students) {
        s.writeToFile(file);
    }
    file.close();
}
void StudentManager::loadFromFile() {
    ifstream file("students.txt");
    if(!file) return;
    while(true) {
        Student s;
        if(file.peek() == EOF) break;
        s.readFromFile(file);
        if(file.fail()) break;
        students.push_back(s);
    }
    file.close();
}
int main() {
    StudentManager sm;
    sm.loadFromFile();
    int choice;
    do {
        cout << "\n1. Add Student";
        cout << "\n2. Display All";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Topper";
        cout << "\n7. Class Stats";
        cout << "\n8. Grade Distribution";
        cout << "\n9. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;
        cout<<choice<<endl;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Try again.\n";
            continue;
        }
        switch(choice) {
            case 1: sm.addStudent(); break;
            case 2: sm.displayAll(); break;
            case 3: sm.searchStudent(); break;
            case 4: sm.updateStudent(); break;
            case 5: sm.deleteStudent(); break;
            case 6: sm.showTopper(); break;
            case 7: sm.classStats(); break;
            case 8: sm.gradeDistribution(); break;
            case 9: sm.saveToFile();
                    cout << "Data saved successfully!\n";
                    break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 9);
    return 0;
}