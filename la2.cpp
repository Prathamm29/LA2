#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string disease;
    string doctor;
    bool admitted;
    int daysAdmitted;
    double costPerDay;
    Patient() : id(0), age(0), admitted(false), daysAdmitted(0), costPerDay(0.0) {}
};

vector<Patient> patients;
const string DATA_FILE = "hospital_data.txt";

void pressEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void saveToFile() {
    ofstream ofs(DATA_FILE);
    if (!ofs) return;
    ofs << patients.size() << '\n';
    for (const auto &p : patients) {
        ofs << p.id << '|' << p.name << '|' << p.age << '|' << p.disease << '|' 
            << p.doctor << '|' << p.admitted << '|' << p.daysAdmitted << '|' << p.costPerDay << '\n';
    }
    ofs.close();
}

void loadFromFile() {
    ifstream ifs(DATA_FILE);
    if (!ifs) return;
    patients.clear();
    size_t n;
    ifs >> n;
    string line; getline(ifs, line);
    for (size_t i = 0; i < n; ++i) {
        if (!getline(ifs, line)) break;
        stringstream ss(line);
        string token;
        Patient p;
        getline(ss, token, '|'); p.id = stoi(token);
        getline(ss, p.name, '|');
        getline(ss, token, '|'); p.age = stoi(token);
        getline(ss, p.disease, '|');
        getline(ss, p.doctor, '|');
        getline(ss, token, '|'); p.admitted = (token == "1" || token == "true");
        getline(ss, token, '|'); p.daysAdmitted = stoi(token);
        getline(ss, token, '|'); p.costPerDay = stod(token);
        patients.push_back(p);
    }
    ifs.close();
}

int findById(int id) {
    for (size_t i = 0; i < patients.size(); ++i)
        if (patients[i].id == id) return (int)i;
    return -1;
}

void addPatient() {
    Patient p;
    cout << "Enter Patient ID: ";
    while (!(cin >> p.id)) { cout << "Invalid input. Try again: "; cin.clear(); cin.ignore(1000, '\n'); }
    if (findById(p.id) != -1) { cout << "Patient already exists.\n"; return; }
    cin.ignore();
    cout << "Enter Name: "; getline(cin, p.name);
    cout << "Enter Age: "; cin >> p.age; cin.ignore();
    cout << "Enter Disease: "; getline(cin, p.disease);
    cout << "Enter Doctor Name: "; getline(cin, p.doctor);
    cout << "Enter Cost per Day: "; cin >> p.costPerDay;
    p.admitted = true;
    cout << "Enter number of days admitted: "; cin >> p.daysAdmitted;
    patients.push_back(p);
    saveToFile();
    cout << "Patient added successfully.\n";
}

void listPatients(bool onlyAdmitted = false) {
    cout << "\n--- Patient Records ---\n";
    if (patients.empty()) { cout << "No records found.\n"; return; }
    cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(6) << "Age"
         << setw(18) << "Disease" << setw(15) << "Doctor" 
         << setw(10) << "Status" << setw(10) << "Days" << setw(10) << "Cost/day" << '\n';
    cout << string(90, '-') << '\n';
    for (auto &p : patients) {
        if (onlyAdmitted && !p.admitted) continue;
        cout << left << setw(6) << p.id << setw(18) << p.name << setw(6) << p.age
             << setw(18) << p.disease << setw(15) << p.doctor
             << setw(10) << (p.admitted ? "Admitted" : "Discharged")
             << setw(10) << p.daysAdmitted << setw(10) << p.costPerDay << '\n';
    }
}

void dischargePatient() {
    int id;
    cout << "Enter Patient ID to discharge: ";
    while (!(cin >> id)) { cout << "Invalid input. Try again: "; cin.clear(); cin.ignore(1000, '\n'); }
    int idx = findById(id);
    if (idx == -1) { cout << "Patient not found.\n"; return; }
    Patient &p = patients[idx];
    if (!p.admitted) { cout << "Already discharged.\n"; return; }
    double total = p.daysAdmitted * p.costPerDay;
    cout << "\n--- Discharge Summary ---\n";
    cout << "Name: " << p.name << "\nAge: " << p.age << "\nDisease: " << p.disease 
         << "\nDoctor: " << p.doctor << "\nDays: " << p.daysAdmitted 
         << "\nTotal Cost: " << total << '\n';
    p.admitted = false;
    saveToFile();
    cout << "Patient discharged.\n";
}

void searchByName() {
    cin.ignore();
    cout << "Enter patient name: ";
    string name; getline(cin, name);
    bool found = false;
    for (auto &p : patients)
        if (p.name == name) {
            cout << "Found: ID " << p.id << ", Disease: " << p.disease << ", Doctor: " << p.doctor
                 << ", Status: " << (p.admitted ? "Admitted" : "Discharged") << '\n';
            found = true;
        }
    if (!found) cout << "No patient found.\n";
}

void removePatient() {
    int id;
    cout << "Enter Patient ID to remove: ";
    while (!(cin >> id)) { cout << "Invalid input. Try again: "; cin.clear(); cin.ignore(1000, '\n'); }
    int idx = findById(id);
    if (idx == -1) { cout << "Patient not found.\n"; return; }
    patients.erase(patients.begin() + idx);
    saveToFile();
    cout << "Record removed.\n";
}

void showMenu() {
    cout << "\n--- Hospital Management System ---\n";
    cout << "1. Add Patient\n";
    cout << "2. List All Patients\n";
    cout << "3. List Admitted Patients\n";
    cout << "4. Discharge Patient\n";
    cout << "5. Search Patient by Name\n";
    cout << "6. Remove Patient Record\n";
    cout << "7. Save & Exit\n";
    cout << "Choice: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    loadFromFile();
    while (true) {
        showMenu();
        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
        switch (ch) {
            case 1: addPatient(); pressEnter(); break;
            case 2: listPatients(false); pressEnter(); break;
            case 3: listPatients(true); pressEnter(); break;
            case 4: dischargePatient(); pressEnter(); break;
            case 5: searchByName(); pressEnter(); break;
            case 6: removePatient(); pressEnter(); break;
            case 7: saveToFile(); cout << "Data saved. Exiting.\n"; return 0;
            default: cout << "Invalid choice.\n";
        }
    }
}
