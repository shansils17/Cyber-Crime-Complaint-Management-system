#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <algorithm>
#include <fstream>
#include <stdexcept>
using namespace std;

// SECTION I: INLINE FUNCTION

inline bool validID(int id)
{
    return id >= 100;
}

// SECTION II: STRUCTURES AND TYPEDEF

struct Contact
{
    string phone;
    string email;
};

struct Complainant
{
    string name;
    Contact contact;
};

typedef Complainant ComplainantInfo;

// SECTION II: FUNCTIONS AND RECURSION

void showID(int id)
{
    cout << "Complaint ID: " << id << endl;
}

void changeStatus(string &status)
{
    status = "Resolved";
}

int digitCount(int n)
{
    if(n == 0)
        return 0;

    return 1 + digitCount(n / 10);
}

// SECTION III: POINTER FUNCTIONS

void updateComplaint(int *id)
{
    if(id != nullptr)
        *id = *id + 1;
}

int* getPointer(int *p)
{
    return p;
}

// SECTION IV: ABSTRACT CLASS

class Reportable
{
public:
    virtual void showReport() const = 0;

    virtual ~Reportable() {}
};

// SECTION IV: CLASS AND ENCAPSULATION

class Complaint : public Reportable
{
private:
    int id;
    string name;
    string crime;
    string status;

    static int totalComplaints;

public:

    // Default constructor
    Complaint()
    {
        id = 0;
        name = "Unknown";
        crime = "Unknown";
        status = "Pending";
        totalComplaints++;
    }

    // Parameterized constructor
    Complaint(int i, string n, string c)
    {
        id = i;
        name = n;
        crime = c;
        status = "Pending";
        totalComplaints++;
    }

    // Destructor
    virtual ~Complaint()
    {
    }

    // This pointer
    void setStatus(string status)
    {
        this->status = status;
    }

    int getID() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    string getCrime() const
    {
        return crime;
    }

    string getStatus() const
    {
        return status;
    }

    // Static member function
    static int getTotal()
    {
        return totalComplaints;
    }

    // Virtual function
    void showReport() const override
    {
        cout << "\nComplaint ID: " << id;
        cout << "\nName: " << name;
        cout << "\nCrime: " << crime;
        cout << "\nStatus: " << status << endl;
    }

    // Friend function
    friend void adminPreview(Complaint c);
};

// Static variable definition
int Complaint::totalComplaints = 0;

// Friend function
void adminPreview(Complaint c)
{
    cout << "\nAdmin Preview";
    cout << "\nID: " << c.id;
    cout << "\nName: " << c.name << endl;
}

// SECTION IV: INHERITANCE AND POLYMORPHISM

class PhishingComplaint : public Complaint
{
public:

    PhishingComplaint(int id, string name)
        : Complaint(id, name, "Phishing")
    {
    }

    void showReport() const override
    {
        cout << "\n--- PHISHING COMPLAINT ---";
        Complaint::showReport();
    }
};

// SECTION III: DYNAMIC MEMORY ALLOCATION

Complaint* createComplaint()
{
    return new Complaint(111, "Demo User", "Online Fraud");
}

// SECTION III: FILE HANDLING

void saveComplaints(vector<Complaint> &complaints)
{
    ofstream file("complaints.txt");

    if(!file)
        throw runtime_error("Unable to open file for writing");

    for(const auto &c : complaints)
    {
        file << c.getID() << " "
             << c.getName() << " "
             << c.getCrime() << " "
             << c.getStatus() << endl;
    }

    file.close();
}

void readComplaints()
{
    ifstream file("complaints.txt");

    if(!file)
        throw runtime_error("Unable to open file for reading");

    string line;

    cout << "\n--- SAVED COMPLAINTS ---\n";

    while(getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

// SECTION V: STL AND ALGORITHMS

void demonstrateSTL(vector<Complaint> &complaints)
{
    cout << "\n--- STL DEMONSTRATION ---\n";

    // LIST
    list<string> crimeTypes =
    {
        "Hacking", "Phishing", "Online Fraud"
    };

    cout << "\nList:\n";

    for(string crime : crimeTypes)
        cout << crime << endl;

    // SET
    set<string> uniqueCrimes =
    {
        "Hacking", "Phishing", "Hacking"
    };

    cout << "\nUnique Crimes:\n";

    for(string crime : uniqueCrimes)
        cout << crime << endl;

    // MAP
    map<int, string> complaintMap;

    for(const auto &c : complaints)
        complaintMap[c.getID()] = c.getName();

    cout << "\nMap:\n";

    for(auto it = complaintMap.begin();
        it != complaintMap.end(); it++)
    {
        cout << it->first << " : "
             << it->second << endl;
    }

    // ITERATORS
    cout << "\nVector Using Iterator:\n";

    for(auto it = complaints.begin();
        it != complaints.end(); it++)
    {
        cout << it->getID() << " ";
    }

    cout << endl;

    // SORT
    vector<int> ids;

    for(const auto &c : complaints)
        ids.push_back(c.getID());

    sort(ids.begin(), ids.end());

    cout << "\nSorted IDs:\n";

    for(int id : ids)
        cout << id << " ";

    cout << endl;

    // FIND
    auto pos = find(ids.begin(), ids.end(), 105);

    if(pos != ids.end())
        cout << "ID 105 Found\n";

    // COUNT
    cout << "Number of ID 105: "
         << count(ids.begin(), ids.end(), 105) << endl;

    // REVERSE
    reverse(ids.begin(), ids.end());

    cout << "Reversed IDs:\n";

    for(int id : ids)
        cout << id << " ";

    cout << endl;

    // MINIMUM AND MAXIMUM
    cout << "Minimum ID: "
         << *min_element(ids.begin(), ids.end()) << endl;

    cout << "Maximum ID: "
         << *max_element(ids.begin(), ids.end()) << endl;
}

// SECTION V: EXCEPTION HANDLING

void checkComplaint(int id)
{
    try
    {
        if(!validID(id))
            throw invalid_argument("Invalid Complaint ID");

        cout << "Valid Complaint ID\n";
    }
    catch(const exception &e)
    {
        cout << "Error: " << e.what() << endl;
    }
}

// SECTION V: TEN TEST CASES

void runTests(vector<Complaint> &complaints)
{
    int passed = 0;
    int failed = 0;

    cout << "\n--- TEST CASE RESULTS ---\n";

    for(int i = 0; i < 10; i++)
    {
        bool result =
            validID(complaints[i].getID()) &&
            complaints[i].getName() != "" &&
            complaints[i].getCrime() != "";

        cout << "Test Case " << i + 1 << " : ";

        if(result)
        {
            cout << "PASSED\n";
            passed++;
        }
        else
        {
            cout << "FAILED\n";
            failed++;
        }
    }

    cout << "\nTotal Passed: " << passed;
    cout << "\nTotal Failed: " << failed << endl;
}

// MAIN FUNCTION

int main()
{
    cout << "====================================\n";
    cout << " CYBERCRIME COMPLAINT MANAGEMENT SYSTEM\n";
    cout << "====================================\n";

    // SECTION I: IF-ELSE
    int choice = 1;

    if(choice == 1)
        cout << "\nComplaint Management Selected\n";
    else
        cout << "\nInvalid Selection\n";

    // SWITCH
    switch(choice)
    {
        case 1:
            cout << "Welcome to the System\n";
            break;

        default:
            cout << "Invalid Choice\n";
    }

    // SECTION II: ARRAY OF STRUCTURES

    ComplainantInfo persons[2] =
    {
        {"Arun", {"9876543210", "arun@email.com"}},
        {"Priya", {"9876543211", "priya@email.com"}}
    };

    cout << "\nFirst Complainant: "
         << persons[0].name << endl;

    // 2D ARRAY

    int monthlyCounts[2][3] =
    {
        {2, 3, 4},
        {1, 2, 3}
    };

    cout << "Monthly Complaint Count: "
         << monthlyCounts[0][0] << endl;

    // CREATE TEN COMPLAINTS

    vector<Complaint> complaints;

    complaints.emplace_back(101, "Arun", "Online Fraud");
    complaints.emplace_back(102, "Priya", "Hacking");
    complaints.emplace_back(103, "Kumar", "Identity Theft");
    complaints.emplace_back(104, "Divya", "Cyber Bullying");
    complaints.emplace_back(105, "Rahul", "Phishing");
    complaints.emplace_back(106, "Meena", "Online Scam");
    complaints.emplace_back(107, "Kavin", "Data Theft");
    complaints.emplace_back(108, "Sneha", "Social Media Abuse");
    complaints.emplace_back(109, "Ajay", "Email Fraud");
    complaints.emplace_back(110, "Nisha", "Online Harassment");

    // SECTION II: FUNCTION CALLS

    showID(101);

    string status = "Pending";
    changeStatus(status);

    cout << "Updated Status: " << status << endl;

    cout << "Number of Digits: "
         << digitCount(101) << endl;

    // FUNCTION POINTER

    bool (*checkID)(int) = validID;

    cout << "Function Pointer Result: "
         << checkID(101) << endl;

    // SECTION III: POINTER

    int number = 101;

    int *ptr = &number;

    cout << "\nPointer Value: " << *ptr << endl;

    updateComplaint(ptr);

    cout << "Updated Number: " << number << endl;

    int *returnedPointer = getPointer(&number);

    cout << "Returned Pointer Value: "
         << *returnedPointer << endl;

    // DYNAMIC MEMORY

    Complaint *dynamicComplaint = createComplaint();

    dynamicComplaint->showReport();

    delete dynamicComplaint;
    dynamicComplaint = nullptr;

    // SECTION IV: STATIC MEMBER

    cout << "\nTotal Complaints: "
         << Complaint::getTotal() << endl;

    // FRIEND FUNCTION

    adminPreview(complaints[0]);

    // UPDATE STATUS

    complaints[0].setStatus("Under Review");

    // POLYMORPHISM

    Reportable *report =
        new PhishingComplaint(112, "Test User");

    report->showReport();

    delete report;
    report = nullptr;

    // DISPLAY ALL COMPLAINTS

    cout << "\n--- ALL COMPLAINTS ---\n";

    for(const auto &c : complaints)
    {
        c.showReport();
    }

    // SECTION III: FILE HANDLING

    try
    {
        saveComplaints(complaints);

        cout << "\nComplaints Saved Successfully\n";

        readComplaints();
    }
    catch(const exception &e)
    {
        cout << "File Error: " << e.what() << endl;
    }

    // SECTION V: STL

    demonstrateSTL(complaints);

    // EXCEPTION HANDLING

    cout << "\n--- EXCEPTION HANDLING ---\n";

    checkComplaint(101);
    checkComplaint(50);

    // TEN TEST CASES

    runTests(complaints);

    cout << "\n====================================\n";
    cout << " PROJECT EXECUTED SUCCESSFULLY\n";
    cout << "====================================\n";

    return 0;
}