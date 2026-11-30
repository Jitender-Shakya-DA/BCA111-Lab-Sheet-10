// Lab Sheet-10: Smart Campus Lost & Found Management System
// Course: BCA I Semester (Session 2026-2027), COER University, Roorkee
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Structure to store item details
struct Item {
    int id;
    char type[15];       // "Lost" or "Found"
    char itemName[50];
    char category[30];   // e.g., ID Card, Wallet, Laptop, Phone, Keys
    char location[50];
    char date[20];
    char reporter[50];
    bool isMatched;
};

const string DATA_FILE = "lost_found_records.txt";

// Function prototypes
void studentLogin();
void reportItem(const char itemType[]);
void searchItem();
void autoMatchRecords();
void viewAllRecords();
void deleteRecord();
void showStatistics();
void exportReport();
void saveToFile(Item items[], int count);
int loadFromFile(Item items[], int max_size);

int main() {
    int choice;
    
    // Perform simulated student login first
    studentLogin();

    do {
        cout << "\n==========================================" << endl;
        cout << "   SMART CAMPUS LOST & FOUND SYSTEM" << endl;
        cout << "==========================================" << endl;
        cout << "1. Report Lost Item" << endl;
        cout << "2. Report Found Item" << endl;
        cout << "3. Search Item" << endl;
        cout << "4. Auto-Match Lost & Found Records" << endl;
        cout << "5. View All Records" << endl;
        cout << "6. Delete Record" << endl;
        cout << "7. Item Statistics" << endl;
        cout << "8. Export Report" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter your choice (1-9): ";
        cin >> choice;
        cin.ignore(); // Clear newline buffer

        switch (choice) {
            case 1:
                reportItem("Lost");
                break;
            case 2:
                reportItem("Found");
                break;
            case 3:
                searchItem();
                break;
            case 4:
                autoMatchRecords();
                break;
            case 5:
                viewAllRecords();
                break;
            case 6:
                deleteRecord();
                break;
            case 7:
                showStatistics();
                break;
            case 8:
                exportReport();
                break;
            case 9:
                cout << "Thank you for using Smart Campus Lost & Found System. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 9." << endl;
        }
    } while (choice != 9);

    return 0;
}

// Module 1: Student Login Simulation
void studentLogin() {
    string studentId, password;
    cout << "==========================================" << endl;
    cout << "          STUDENT PORTAL LOGIN" << endl;
    cout << "==========================================" << endl;
    cout << "Enter Student Roll No / ID: ";
    getline(cin, studentId);
    cout << "Enter Password: ";
    getline(cin, password);
    cout << "Login Successful! Welcome, Student " << studentId << "." << endl;
}

// Helper: Load records from file
int loadFromFile(Item items[], int max_size) {
    ifstream inFile(DATA_FILE);
    if (!inFile.is_open()) {
        return 0; // File doesn't exist yet
    }

    int count = 0;
    while (count < max_size && inFile >> items[count].id) {
        inFile.ignore();
        inFile.getline(items[count].type, 15);
        inFile.getline(items[count].itemName, 50);
        inFile.getline(items[count].category, 30);
        inFile.getline(items[count].location, 50);
        inFile.getline(items[count].date, 20);
        inFile.getline(items[count].reporter, 50);
        inFile >> items[count].isMatched;
        inFile.ignore();
        count++;
    }
    inFile.close();
    return count;
}

// Helper: Save records to file
void saveToFile(Item items[], int count) {
    ofstream outFile(DATA_FILE);
    for (int i = 0; i < count; i++) {
        outFile << items[i].id << endl;
        outFile << items[i].type << endl;
        outFile << items[i].itemName << endl;
        outFile << items[i].category << endl;
        outFile << items[i].location << endl;
        outFile << items[i].date << endl;
        outFile << items[i].reporter << endl;
        outFile << items[i].isMatched << endl;
    }
    outFile.close();
}

// Modules 2 & 3: Report Lost or Found Item
void reportItem(const char itemType[]) {
    Item items[200];
    int count = loadFromFile(items, 200);

    Item newItem;
    newItem.id = (count > 0) ? items[count - 1].id + 1 : 101;
    
    // Copy type safely
    int t = 0;
    while (itemType[t] != '\0') {
        newItem.type[t] = itemType[t];
        t++;
    }
    newItem.type[t] = '\0';

    cout << "\n--- Report " << newItem.type << " Item ---" << endl;
    cout << "Enter Item Name (e.g., iPhone 13, Leather Wallet): ";
    cin.getline(newItem.itemName, 50);

    cout << "Enter Category (ID Card / Wallet / Laptop / Phone / Keys / Other): ";
    cin.getline(newItem.category, 30);

    cout << "Enter Location " << (string(newItem.type) == "Lost" ? "Lost Near" : "Found At") << ": ";
    cin.getline(newItem.location, 50);

    cout << "Enter Date (DD/MM/YYYY): ";
    cin.getline(newItem.date, 20);

    cout << "Enter Reporter Name & Contact: ";
    cin.getline(newItem.reporter, 50);

    newItem.isMatched = false;

    items[count] = newItem;
    count++;

    saveToFile(items, count);
    cout << "Success! " << newItem.type << " item recorded with ID: " << newItem.id << endl;
}

// Module 4: Search Item
void searchItem() {
    Item items[200];
    int count = loadFromFile(items, 200);

    if (count == 0) {
        cout << "No records found in the system." << endl;
        return;
    }

    char keyword[50];
    cout << "Enter item name or category to search: ";
    cin.getline(keyword, 50);

    bool found = false;
    cout << "\n--- Search Results ---" << endl;
    cout << left << setw(6) << "ID" << setw(8) << "Type" << setw(20) << "Item Name" 
         << setw(15) << "Category" << setw(20) << "Location" << setw(12) << "Date" << endl;
    cout << string(85, '-') << endl;

    for (int i = 0; i < count; i++) {
        // Simple substring matching simulation
        string nameStr(items[i].itemName);
        string catStr(items[i].category);
        string keyStr(keyword);

        if (nameStr.find(keyStr) != string::npos || catStr.find(keyStr) != string::npos) {
            cout << left << setw(6) << items[i].id 
                 << setw(8) << items[i].type 
                 << setw(20) << items[i].itemName 
                 << setw(15) << items[i].category 
                 << setw(20) << items[i].location 
                 << setw(12) << items[i].date << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No matching items found for keyword: " << keyword << endl;
    }
}

// Module 5: Auto Match Lost & Found
void autoMatchRecords() {
    Item items[200];
    int count = loadFromFile(items, 200);

    if (count < 2) {
        cout << "Not enough records to perform auto-matching." << endl;
        return;
    }

    bool matchFound = false;
    cout << "\n==========================================" << endl;
    cout << "       AUTO-MATCHED LOST & FOUND ITEMS" << endl;
    cout << "==========================================" << endl;

    for (int i = 0; i < count; i++) {
        if (string(items[i].type) == "Lost" && !items[i].isMatched) {
            for (int j = 0; j < count; j++) {
                if (string(items[j].type) == "Found" && !items[j].isMatched) {
                    // Match if category is identical
                    if (string(items[i].category) == string(items[j].category)) {
                        cout << "Potential Match Found!" << endl;
                        cout << "  [Lost ID " << items[i].id << "] " << items[i].itemName 
                             << " (Lost by: " << items[i].reporter << ")" << endl;
                        cout << "  [Found ID " << items[j].id << "] " << items[j].itemName 
                             << " (Found by: " << items[j].reporter << ")" << endl;
                        cout << "------------------------------------------" << endl;
                        matchFound = true;
                    }
                }
            }
        }
    }

    if (!matchFound) {
        cout << "No automatic matches found at this time." << endl;
    }
}

// Module 6: View All Records
void viewAllRecords() {
    Item items[200];
    int count = loadFromFile(items, 200);

    if (count == 0) {
        cout << "No records available." << endl;
        return;
    }

    cout << "\n==========================================================================================" << endl;
    cout << "                               ALL LOST & FOUND RECORDS" << endl;
    cout << "==========================================================================================" << endl;
    cout << left << setw(6) << "ID" << setw(8) << "Type" << setw(18) << "Item Name" 
         << setw(15) << "Category" << setw(18) << "Location" << setw(12) << "Date" << setw(20) << "Reporter" << endl;
    cout << string(95, '-') << endl;

    for (int i = 0; i < count; i++) {
        cout << left << setw(6) << items[i].id 
             << setw(8) << items[i].type 
             << setw(18) << items[i].itemName 
             << setw(15) << items[i].category 
             << setw(18) << items[i].location 
             << setw(12) << items[i].date 
             << setw(20) << items[i].reporter << endl;
    }
    cout << string(95, '-') << endl;
}

// Module 7: Delete Record
void deleteRecord() {
    Item items[200];
    int count = loadFromFile(items, 200);

    if (count == 0) {
        cout << "No records to delete." << endl;
        return;
    }

    int targetId;
    cout << "Enter Record ID to delete: ";
    cin >> targetId;

    int index = -1;
    for (int i = 0; i < count; i++) {
        if (items[i].id == targetId) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Record with ID " << targetId << " not found." << endl;
        return;
    }

    for (int i = index; i < count - 1; i++) {
        items[i] = items[i + 1];
    }
    count--;

    saveToFile(items, count);
    cout << "Record ID " << targetId << " successfully deleted." << endl;
}

// Module 8: Item Statistics
void showStatistics() {
    Item items[200];
    int count = loadFromFile(items, 200);

    int lostCount = 0, foundCount = 0;
    for (int i = 0; i < count; i++) {
        if (string(items[i].type) == "Lost") lostCount++;
        else if (string(items[i].type) == "Found") foundCount++;
    }

    cout << "\n==========================================" << endl;
    cout << "         LOST & FOUND STATISTICS" << endl;
    cout << "==========================================" << endl;
    cout << "Total Records in System : " << count << endl;
    cout << "Total Lost Items Reported : " << lostCount << endl;
    cout << "Total Found Items Reported: " << foundCount << endl;
    cout << "==========================================" << endl;
}

// Module 9: Export Report
void exportReport() {
    Item items[200];
    int count = loadFromFile(items, 200);

    ofstream reportFile("Campus_Lost_Found_Summary_Report.txt");
    reportFile << "==================================================" << endl;
    reportFile << "     COER UNIVERSITY - CAMPUS LOST & FOUND REPORT" << endl;
    reportFile << "==================================================" << endl;
    reportFile << left << setw(6) << "ID" << setw(8) << "Type" << setw(18) << "Item Name" 
               << setw(15) << "Category" << setw(18) << "Location" << setw(12) << "Date" << endl;
    reportFile << string(77, '-') << endl;

    for (int i = 0; i < count; i++) {
        reportFile << left << setw(6) << items[i].id 
                   << setw(8) << items[i].type 
                   << setw(18) << items[i].itemName 
                   << setw(15) << items[i].category 
                   << setw(18) << items[i].location 
                   << setw(12) << items[i].date << endl;
    }
    reportFile.close();
    cout << "Report successfully exported to 'Campus_Lost_Found_Summary_Report.txt'!" << endl;
}
