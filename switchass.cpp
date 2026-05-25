#include <iostream>
#include <vector> //For storing multiple student records dynamically
#include <string> //For handling student names and strings
#include <iomanip> //For creating beautiful tables (setw, fixed)
#include <algorithm> // For sorting and ranking logic
#include <fstream> // For file handling (saving and loading data)
#include <cstring> // For handling C-style strings (strcpy, strcmp)


using namespace std;

// Student structure matching Texas College Requirements
struct Student {
    char id[20], name[50], section[10];
    float marks[5]; // 0: Business English, 1: Principle of IT, 2: Comp. Architecture, 3: Intro to C++, 4: Maths & Stats
    float attendance, total, per;
    char grade[5], status[35];
    int rank = 0;
};

// Function to calculate results based on 80% attendance policy
void calculateResult(Student &s) {
    bool subjectFail = false;
    s.total = 0;
    for(int i = 0; i < 5; i++) {
        s.total += s.marks[i];
        if(s.marks[i] < 40) subjectFail = true;
    }
    s.per = s.total / 5;

    // Texas College Rules (80% Attendance)
    if (s.attendance < 80) {
        strcpy(s.grade, "NQ");   // Copies the string "NQ" into the student's grade variable
        strcpy(s.status, "Not Qualified (Attendance)");  
    } else if (subjectFail) {
        strcpy(s.grade, "F");
        strcpy(s.status, "Fail (Subject Failure)");
    } else {
        strcpy(s.status, "Pass");
        if (s.per >= 90) strcpy(s.grade, "A+");
        else if (s.per >= 80) strcpy(s.grade, "A");
        else if (s.per >= 70) strcpy(s.grade, "B");
        else if (s.per >= 60) strcpy(s.grade, "C");
        else strcpy(s.grade, "D");
    }
}

// File Operations: Permanent Data Storage
void saveData(const vector<Student>& sList) {
    ofstream outFile("students.dat", ios::binary | ios::trunc);
    for (const auto& s : sList) {
        outFile.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }
    outFile.close();
}

void loadData(vector<Student>& sList) {
    sList.clear();
    ifstream inFile("students.dat", ios::binary);
    if(!inFile) return; 
    Student s;
    while (inFile.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        sList.push_back(s);
    }
    inFile.close();
}

// Ranking with Tie-break Logic (Percentage > Attendance > ID)
void generateRanking(vector<Student> &sList) {
    if(sList.empty()) return;
    sort(sList.begin(), sList.end(), [](const Student &a, const Student &b) {
        if (a.per != b.per) return a.per > b.per; 
        if (a.attendance != b.attendance) return a.attendance > b.attendance; 
        return string(a.id) < string(b.id); 
    });
    for(int i = 0; i < (int)sList.size(); i++) sList[i].rank = i + 1;
}

// Display results in a professional tabular view
void displayTable(const vector<Student> &sList) {
    if(sList.empty()) { cout << "\n[!] No records found."; return; }
    cout << "\n" << string(120, '=') << endl;
    cout << left << setw(15) << "ID" << setw(20) << "Name" << setw(10) << "Sec" << setw(10) << "Att%" 
         << setw(10) << "Per%" << setw(10) << "Grade" << setw(30) << "Status" << "Rank" << endl;
    cout << string(120, '-') << endl;
    for (const auto &st : sList) {
        cout << left << setw(15) << st.id << setw(20) << st.name << setw(10) << st.section 
             << setw(10) << fixed << setprecision(1) << st.attendance 
             << setw(10) << st.per << setw(10) << st.grade << setw(30) << st.status << st.rank << endl;
    }
    cout << string(120, '=') << endl;
}

int main() {
    vector<Student> students;
    loadData(students); 
    string subNames[5] = {"Business English", "Principle of IT", "Comp. Architecture", "Intro to C++", "Maths & Stats"};
    int choice;

    do {
        cout << "\n==== TEXAS COLLEGE STUDENT MANAGEMENT SYSTEM ====";
        cout << "\n1. Add Student Record";
        cout << "\n2. View All Records & Rankings";
        cout << "\n3. Search Student by ID";
        cout << "\n4. Update Student Record";
        cout << "\n5. Delete Student Record";
        cout << "\n6. Exit";
        cout << "\n=================================================";
        cout <<endl;
        cout << "\nEnter choice(1-6): ";
        
        if (!(cin >> choice)) { 
            cin.clear(); 
            cin.ignore(1000, '\n'); 
            continue; 
        }

        switch(choice) {
            case 1: {
                Student s;
                cin.ignore();
                cout << "Enter Student ID: "; cin.getline(s.id, 20);
                cout << "Enter Full Name: "; cin.getline(s.name, 50);
                cout << "Enter Section: "; cin.getline(s.section, 10);
                
                do {
                    cout << "Attendance % (0-100): "; cin >> s.attendance;
                    if(s.attendance < 0 || s.attendance > 100)
                        cout << "[Error] Invalid attendance! Try again.\n";
                } while(s.attendance < 0 || s.attendance > 100);

                cout << "Enter Marks for Subjects (0-100):\n";
                for(int i = 0; i < 5; i++) {
                    do {
                        cout << " " << subNames[i] << ": "; cin >> s.marks[i];
                        if(s.marks[i] < 0 || s.marks[i] > 100)
                            cout << "[Error] Invalid marks! Try again.\n";
                    } while(s.marks[i] < 0 || s.marks[i] > 100);
                }
                calculateResult(s);
                students.push_back(s);
                saveData(students);
                cout << "[Success] Record added!\n";
                break;
            }
            case 2:
                generateRanking(students);
                displayTable(students);
                break;
            case 3: {
                cin.ignore();
                char sid[20]; cout << "Enter ID to Search: "; cin.getline(sid, 20);
                bool found = false;
                for(auto &st : students) if(strcmp(st.id, sid) == 0) { 
                    vector<Student> t = {st}; displayTable(t); found = true; break; 
                }
                if(!found) cout << "[!] Student ID not found!\n";
                break;
            }
            case 4: {
                cin.ignore();
                char uid[20]; cout << "Enter ID to Update: "; cin.getline(uid, 20);
                for(auto &s : students) if(strcmp(s.id, uid) == 0) {
                    cout << "New Attendance: "; cin >> s.attendance;
                    for(int i=0; i<5; i++) { cout << " New " << subNames[i] << ": "; cin >> s.marks[i]; }
                    calculateResult(s);
                    saveData(students);
                    cout << "[Success] Updated!\n"; break;
                }
                break;
            }
            case 5: {
                cin.ignore();
                char did[20]; cout << "Enter ID to Delete: "; cin.getline(did, 20);
                students.erase(remove_if(students.begin(), students.end(), [&](Student &st){
                    return strcmp(st.id, did) == 0;
                }), students.end());
                saveData(students);
                cout << "[Success] Deleted!\n";
                break;
            }
            case 6:
                cout << "Exiting system. Data saved successfully.\n";
                break;
            default:
                cout << "[!] Invalid choice! Please select 1-6.\n";
        }
    } while (choice != 6);

    return 0;
}