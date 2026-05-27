#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <exception>
using namespace std;
class InvalidDataException : public exception {
private:
    string message;
public:
    InvalidDataException(const string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class Document {
private:
    string name;
public:
    Document(string n) : name(n) {}
    string getName() const {
        return name;
    }
};

class Person {
protected:
    string lastName;
    string firstName;
    string phone;
    string email;
public:
    Person(string ln, string fn, string ph, string em)
        : lastName(ln), firstName(fn), phone(ph), email(em) {}
    virtual void printInfo() const = 0;
    virtual bool isAdmitted() const = 0;
    virtual double getScore() const = 0;
    virtual string getLastName() const = 0;
    virtual string getSpecialty() const { return ""; }
    virtual string getType() const = 0;
    virtual string getExtraData() const { return ""; }
    string getFirstName() const { return firstName; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }
    string getFullName() const { return lastName + " " + firstName; }
    virtual ~Person() {}
};

class Applicant : public Person {
protected:
    string specialty;
    double score;
    vector<Document> documents;
public:
    Applicant(string ln, string fn, string ph, string em,
              string spec, double sc)
        : Person(ln, fn, ph, em), specialty(spec),score(0){
        if (sc < 100 || sc > 200)
            throw InvalidDataException("Score must be between 100 and 200!");
        score = sc;
        documents.push_back(Document("Passport"));
        documents.push_back(Document("Education Document"));
    }
    double getScore() const override {
        return score;
    }
    bool isAdmitted() const override {
        return score >= 120;
    }
    string getSpecialty() const {
         return specialty; }
    string getLastName() const override {
        return lastName;
    }
    virtual void printInfo() const override {
        cout << "Full Name: " << lastName << " " << firstName << endl;
        cout << "Phone: " << phone << endl;
        cout << "Email: " << email << endl;
        cout << "Specialty: " << specialty << endl;
        cout << "Score: " << score << endl;
        cout << "Status: " 
       << (isAdmitted() ? "Admitted" : "Not Admitted") 
       << endl;
        cout << "Documents: ";
        for (const auto& d : documents)
            cout << d.getName() << " ";

        cout << endl;
    }
};

class BachelorApplicant : public Applicant {
private:
    string schoolName;
public:
    BachelorApplicant(string ln, string fn, string ph, string em,
                      string spec, double sc, string school)
        : Applicant(ln, fn, ph, em, spec, sc), schoolName(school) {}
    string getType() const override {
        return "B";
    }
    string getExtraData() const override {
        return schoolName;
    }
    void printInfo() const override {
        cout << "\n BACHELOR APPLICANT " << endl;
        Applicant::printInfo();
        cout << "School / Lyceum: " << schoolName << endl;
    }
};

class MasterApplicant : public Applicant {
private:
    string diploma;
public:
    MasterApplicant(string ln, string fn, string ph, string em,
                    string spec, double sc, string dip)
        : Applicant(ln, fn, ph, em, spec, sc), diploma(dip) {}

    string getType() const override {
        return "M";
    }
    string getExtraData() const override {
        return diploma;
    }
    void printInfo() const override {
        cout << "\n MASTER APPLICANT " << endl;
        Applicant::printInfo();
        cout << "Bachelor Diploma: " << diploma << endl;
    }
};
class AdmissionSystem {
private:
    vector<Person*> applicants;
    vector<Person*> getApplicants() const {
    return applicants;
}
public:
    void addApplicant(Person* p) {
        applicants.push_back(p);
    }
    void addApplicantInteractive() {
    int type;
    string ln, fn, ph, em, spec, extra;
    double score;

    cout << "1 - Bachelor, 2 - Master: ";
    cin >> type;

    cout << "Last name: "; cin >> ln;
    cout << "First name: "; cin >> fn;
    cout << "Phone: "; cin >> ph;
    cout << "Email: "; cin >> em;
    cout << "Specialty: "; cin >> spec;
    cout << "Score: "; cin >> score;

    try {
        Person* p = nullptr;

        if (type == 1) {
            cout << "School: ";
            cin >> extra;
            p = new BachelorApplicant(ln, fn, ph, em, spec, score, extra);
        }
        else {
            cout << "Diploma: ";
            cin >> extra;
            p = new MasterApplicant(ln, fn, ph, em, spec, score, extra);
        }
        addApplicant(p);

        ofstream dbFile("database.txt", ios::app);
        if (!dbFile.is_open()) {
            cout << "Warning: Cannot open database.txt for writing. Data added in memory only." << endl;
        } else {
            dbFile << p->getType() << " "
                   << p->getLastName() << " "
                   << p->getFirstName() << " "
                   << p->getPhone() << " "
                   << p->getEmail() << " "
                   << p->getSpecialty() << " "
                   << p->getScore() << " "
                   << p->getExtraData() << "\n";
        }

        cout << "Added successfully!\n";
    }
    catch (InvalidDataException& e) {
        cout << e.what() << endl;
    }
}
    void showAll() const {
        cout << "\n ALL APPLICANTS " << endl;
        for (const auto& a : applicants)
            a->printInfo();
    }
    void sortByScore() {
        sort(applicants.begin(), applicants.end(),
            [](Person* a, Person* b) {
                return a->getScore() > b->getScore();
            });
    }
    void searchByLastName(const string& name) const {
        bool found = false;
        for (const auto& a : applicants) {
            if (a->getLastName() == name) {
                a->printInfo();
                found = true;
            }
        }
        if (!found)
            cout << "Applicant not found.\n";
    }
    void saveToFile(const string& filename, bool onlyAdmitted = false) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file '" << filename << "' for writing." << endl;
        return;
    }

    file << "UNIVERSITY APPLICANTS DATABASE\n\n";
    for (const auto& a : applicants) {
        bool admitted = (a->isAdmitted());

        if (onlyAdmitted && !admitted)
            continue;

        file << "Type: " << a->getType() << "\n"
             << "Full Name: " << a->getLastName() << " " << a->getFirstName() << "\n"
             << "Phone: " << a->getPhone() << "\n"
             << "Email: " << a->getEmail() << "\n"
             << "Specialty: " << a->getSpecialty() << "\n"
             << "Score: " << a->getScore() << "\n"
             << "Status: " << (admitted ? "Admitted" : "Not Admitted") << "\n"
             << "Extra: " << a->getExtraData() << "\n"
             << "-----------------------------------\n";
    }
}
    ~AdmissionSystem() {
        for (auto p : applicants)
            delete p;
    }
    void loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file '" << filename << "' for reading." << endl;
        return;
    }
    for (auto p : applicants)
    delete p;
    applicants.clear();

    string type, ln, fn, ph, em, spec, extra;
    double score;
    while (file >> type >> ln >> fn >> ph >> em >> spec >> score >> extra) {
        try {
            Person* p;

            if (type == "B"){
                p = new BachelorApplicant(ln, fn, ph, em, spec, score, extra);
            }else{
                p = new MasterApplicant(ln, fn, ph, em, spec, score, extra);
            }
                applicants.push_back(p);
        }
        catch (...) {
            cout << "Invalid data skipped\n";
        }
    }
}
void showRatingBySpecialty() const {
    string type, spec;
    cout << "Enter type (B/M): ";
    cin >> type;
    cout << "Enter specialty: ";
    cin >> spec;

    vector<Person*> list;

    for (auto a : applicants) {
        if (a->getType() == type && a->getSpecialty() == spec)
            list.push_back(a);
    }

    sort(list.begin(), list.end(),
        [](Person* a, Person* b) {
            return a->getScore() > b->getScore();
        });

    cout << "\nRATING:\n";
    for (auto a : list) {
        cout << a->getFullName()
             << " - " << a->getScore()
             << (a->getScore() >= 120 ? " (Admitted)" : " (Not admitted)")
             << endl;
    }
}
};
int main() {
    int choice;
    AdmissionSystem system;

    do {
        cout << "\n1. Applicant\n2. Admin\n0. Exit\n";
        cin >> choice;

        if (choice == 1) {
            int c;
            cout << "\n1. Register\n2. View rating\n";
            cin >> c;

            if (c == 1) system.addApplicantInteractive();
            else if (c == 2) system.showRatingBySpecialty();
        }
        else if (choice == 2) {
            string pass;
            cout << "Enter password: ";
            cin >> pass;

            if (pass != "1234") {
                cout << "Wrong password!\n";
                continue;
            }

            int adminChoice;

            do {
                cout << "\nADMIN MENU\n";
                cout << "1. Add applicant manually\n";
                cout << "2. Load from file\n";
                cout << "3. Show all applicants\n";
                cout << "4. Search by last name\n";
                cout << "5. Save to file\n";
                cout << "6. Show rating by specialty\n";
                cout << "0. Exit\n";

                cin >> adminChoice;

                switch (adminChoice) {
                    case 1:
                        system.addApplicantInteractive();
                        break;

                    case 2:
                        system.loadFromFile("database.txt");
                        cout << "Loaded successfully!\n";
                        break;

                    case 3:
                        system.showAll();
                        break;

                    case 4: {
                        string name;
                        cout << "Enter last name: ";
                        cin >> name;
                        system.searchByLastName(name);
                        break;
                    }

                    case 5:
                        system.saveToFile("applicants.txt", true);
                        cout << "Saved only admitted applicants to applicants.txt!" << endl;
                        break;

                    case 6:
                        system.showRatingBySpecialty();
                        break;
                }

            } while (adminChoice != 0);
        }

    } while (choice != 0);

    return 0;
}