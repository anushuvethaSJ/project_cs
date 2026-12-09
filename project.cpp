
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>

using namespace std;

// Student Class
class Student {
public:
    string regNo, name, department;
    double cgpa;
    int arrears;
    bool placed;
    string placedCompany;

    Student(string r, string n, string d, double c, int a) {
        regNo = r;
        name = n;
        department = d;
        cgpa = c;
        arrears = a;
        placed = false;
        placedCompany = "Not Placed";
    }
};

// Company Class
class Company {
public:
    string name, role;
    double minCGPA, package;
    int maxArrears;

    Company(string n, string r, double c, int a, double p) {
        name = n;
        role = r;
        minCGPA = c;
        maxArrears = a;
        package = p;
    }

    bool isEligible(Student s) {
        return s.cgpa >= minCGPA &&
               s.arrears <= maxArrears;
    }
};

vector<Student> students;
vector<Company> companies;

// Convert string to double
double stringToDouble(string str) {
    stringstream ss(str);
    double value = 0;
    ss >> value;
    return value;
}

// Convert string to integer
int stringToInt(string str) {
    stringstream ss(str);
    int value = 0;
    ss >> value;
    return value;
}

// Input Functions
string getText(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

double getDouble(string message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input! Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int getInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input! Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Save Students
void saveStudents() {
    ofstream file("students.txt");

    if (!file) {
        cout << "Error opening student file!\n";
        return;
    }

    for (int i = 0; i < (int)students.size(); i++) {
        Student s = students[i];

        file << s.regNo << "|"
             << s.name << "|"
             << s.department << "|"
             << s.cgpa << "|"
             << s.arrears << "|"
             << s.placed << "|"
             << s.placedCompany << "\n";
    }

    file.close();
}

// Save Companies
void saveCompanies() {
    ofstream file("companies.txt");

    if (!file) {
        cout << "Error opening company file!\n";
        return;
    }

    for (int i = 0; i < (int)companies.size(); i++) {
        Company c = companies[i];

        file << c.name << "|"
             << c.role << "|"
             << c.minCGPA << "|"
             << c.maxArrears << "|"
             << c.package << "\n";
    }

    file.close();
}

// Load Students
void loadStudents() {
    ifstream file("students.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string r, n, d, cg, ar, pl, pc;

        if (getline(ss, r, '|') &&
            getline(ss, n, '|') &&
            getline(ss, d, '|') &&
            getline(ss, cg, '|') &&
            getline(ss, ar, '|') &&
            getline(ss, pl, '|') &&
            getline(ss, pc)) {

            Student s(r, n, d,
                      stringToDouble(cg),
                      stringToInt(ar));

            s.placed = (pl == "1");
            s.placedCompany = pc;

            students.push_back(s);
        }
    }

    file.close();
}

// Load Companies
void loadCompanies() {
    ifstream file("companies.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string n, r, cg, ar, p;

        if (getline(ss, n, '|') &&
            getline(ss, r, '|') &&
            getline(ss, cg, '|') &&
            getline(ss, ar, '|') &&
            getline(ss, p)) {

            Company c(n, r,
                      stringToDouble(cg),
                      stringToInt(ar),
                      stringToDouble(p));

            companies.push_back(c);
        }
    }

    file.close();
}

// Student Registration
void registerStudent() {
    cout << "\n--- STUDENT REGISTRATION ---\n";

    string reg = getText("Enter Register Number: ");

    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].regNo == reg) {
            cout << "Register number already exists!\n";
            return;
        }
    }

    string name = getText("Enter Student Name: ");
    string dept = getText("Enter Department: ");

    double cgpa = getDouble("Enter CGPA (0-10): ");

    while (cgpa > 10) {
        cout << "CGPA cannot exceed 10.\n";
        cgpa = getDouble("Enter CGPA (0-10): ");
    }

    int arrears = getInt("Enter Number of Arrears: ");

    Student s(reg, name, dept, cgpa, arrears);

    students.push_back(s);

    saveStudents();

    cout << "\nStudent registered successfully!\n";
}

// Display Students
void displayStudents() {
    cout << "\n--- STUDENT DETAILS ---\n";

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    for (int i = 0; i < (int)students.size(); i++) {
        Student s = students[i];

        cout << "\nRegister Number: " << s.regNo;
        cout << "\nName: " << s.name;
        cout << "\nDepartment: " << s.department;
        cout << "\nCGPA: " << s.cgpa;
        cout << "\nArrears: " << s.arrears;

        cout << "\nPlacement Status: "
             << (s.placed ? "Placed" : "Not Placed");

        if (s.placed) {
            cout << "\nCompany: " << s.placedCompany;
        }

        cout << "\n--------------------------\n";
    }
}

// Add Company
void addCompany() {
    cout << "\n--- COMPANY REGISTRATION ---\n";

    string name = getText("Enter Company Name: ");
    string role = getText("Enter Job Role: ");

    double cgpa = getDouble("Minimum CGPA Required: ");

    while (cgpa > 10) {
        cout << "CGPA cannot exceed 10.\n";
        cgpa = getDouble("Minimum CGPA Required: ");
    }

    int arrears = getInt("Maximum Allowed Arrears: ");
    double package = getDouble("Package (in LPA): ");

    Company c(name, role, cgpa, arrears, package);

    companies.push_back(c);

    saveCompanies();

    cout << "\nCompany added successfully!\n";
}

// Display Companies
void displayCompanies() {
    cout << "\n--- AVAILABLE COMPANIES ---\n";

    if (companies.empty()) {
        cout << "No companies available.\n";
        return;
    }

    for (int i = 0; i < (int)companies.size(); i++) {
        Company c = companies[i];

        cout << "\nCompany " << i + 1;
        cout << "\nName: " << c.name;
        cout << "\nJob Role: " << c.role;
        cout << "\nMinimum CGPA: " << c.minCGPA;
        cout << "\nMaximum Arrears: " << c.maxArrears;
        cout << "\nPackage: " << c.package << " LPA\n";
    }
}

// Check Eligibility
void checkEligibility() {
    string reg = getText("\nEnter Register Number: ");

    for (int i = 0; i < (int)students.size(); i++) {
        Student s = students[i];

        if (s.regNo == reg) {
            cout << "\nEligibility Results for " << s.name << "\n";

            if (companies.empty()) {
                cout << "No companies registered yet.\n";
                return;
            }

            for (int j = 0; j < (int)companies.size(); j++) {
                Company c = companies[j];

                cout << "\nCompany: " << c.name;
                cout << "\nRole: " << c.role;

                if (c.isEligible(s)) {
                    cout << "\nStatus: ELIGIBLE\n";
                }
                else {
                    cout << "\nStatus: NOT ELIGIBLE\n";
                }
            }

            return;
        }
    }

    cout << "Student not found!\n";
}

// Mark Placement
void markPlacement() {
    string reg = getText("\nEnter Student Register Number: ");

    for (int i = 0; i < (int)students.size(); i++) {

        if (students[i].regNo == reg) {

            if (students[i].placed) {
                cout << "Student is already placed!\n";
                return;
            }

            cout << "\nAvailable eligible companies:\n";

            vector<int> eligible;

            for (int j = 0; j < (int)companies.size(); j++) {

                if (companies[j].isEligible(students[i])) {
                    eligible.push_back(j);

                    cout << eligible.size() << ". "
                         << companies[j].name << "\n";
                }
            }

            if (eligible.empty()) {
                cout << "No eligible companies found.\n";
                return;
            }

            int choice = getInt("Select Company Number: ");

            if (choice < 1 || choice > (int)eligible.size()) {
                cout << "Invalid company selection!\n";
                return;
            }

            Company c = companies[eligible[choice - 1]];

            students[i].placed = true;
            students[i].placedCompany = c.name;

            saveStudents();

            cout << "\nPlacement updated successfully!\n";
            cout << "Student: " << students[i].name << "\n";
            cout << "Company: " << c.name << "\n";

            return;
        }
    }

    cout << "Student not found!\n";
}

// Placement Statistics
void placementStatistics() {
    int placedCount = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].placed) {
            placedCount++;
        }
    }

    int total = students.size();
    int unplaced = total - placedCount;

    cout << "\n--- PLACEMENT STATISTICS ---\n";

    cout << "Total Students: " << total << "\n";
    cout << "Placed Students: " << placedCount << "\n";
    cout << "Unplaced Students: " << unplaced << "\n";

    double percentage = 0;

    if (total > 0) {
        percentage = (placedCount * 100.0) / total;
    }

    cout << fixed << setprecision(2);

    cout << "Placement Percentage: "
         << percentage << "%\n";
}

// Main Function
int main() {

    loadStudents();
    loadCompanies();

    int choice;

    do {
        cout << "\n====================================\n";
        cout << " COLLEGE PLACEMENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Student Registration\n";
        cout << "2. View Student Details\n";
        cout << "3. Add Company\n";
        cout << "4. View Companies\n";
        cout << "5. Check Placement Eligibility\n";
        cout << "6. Mark Student Placement\n";
        cout << "7. Placement Statistics\n";
        cout << "8. Exit\n";

        choice = getInt("\nEnter Your Choice: ");

        switch (choice) {

            case 1:
                registerStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                addCompany();
                break;

            case 4:
                displayCompanies();
                break;

            case 5:
                checkEligibility();
                break;

            case 6:
                markPlacement();
                break;

            case 7:
                placementStatistics();
                break;

            case 8:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}
