#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

const int MAX_MEMBERS = 3;
const int DAYS_IN_WEEK = 7;
const int NUM_EQUIPMENT = 3;
const int NUM_SLOTS = 4;
const string DATA_FILE = "gym_data.txt";

enum MembershipPlan {
    PLAN_MONTHLY = 1,
    PLAN_QUARTERLY = 2,
    PLAN_ANNUAL = 3
};

enum FeeStatus {
    FEE_UNPAID = 0,
    FEE_PAID = 1
};

enum MenuOption {
    OPT_REGISTER = 1,
    OPT_MARK_ATTENDANCE = 2,
    OPT_VIEW_ATTENDANCE = 3,
    OPT_BOOK_SLOT = 4,
    OPT_SEARCH_MEMBER = 5,
    OPT_UPDATE_FEE = 6,
    OPT_SAVE_LOAD = 7,
    OPT_EXIT = 8
};

struct Member {
    int id;
    string name;
    MembershipPlan plan;
    FeeStatus feeStatus;
    bool registered;
};

const string EQUIPMENT_NAMES[NUM_EQUIPMENT] = {
    "Treadmill",
    "Bench Press",
    "Squat Rack"
};

const string SLOT_TIMES[NUM_SLOTS] = {
    "8AM",
    "12PM",
    "4PM",
    "8PM"
};

const string DAY_NAMES[DAYS_IN_WEEK] = {
    "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            char nextChar = cin.peek();
            if (nextChar == '\n' || nextChar == '\r' || nextChar == ' ' || nextChar == EOF) {
                if (value >= minVal && value <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return value;
                }
            }
        }
        cout << "Invalid input. Please enter a number from " << minVal << " to " << maxVal << ".\n";
        clearInputBuffer();
    }
}

string readNonEmptyLine(const string& prompt) {
    string text;
    while (true) {
        cout << prompt;
        getline(cin, text);

        size_t start = text.find_first_not_of(" \t\r\n");
        if (start != string::npos) {
            size_t end = text.find_last_not_of(" \t\r\n");
            return text.substr(start, end - start + 1);
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

string planToString(MembershipPlan plan) {
    switch (plan) {
        case PLAN_MONTHLY:
            return "Monthly";
        case PLAN_QUARTERLY:
            return "Quarterly";
        case PLAN_ANNUAL:
            return "Annual";
        default:
            return "Unknown";
    }
}

string feeStatusToString(FeeStatus status) {
    return (status == FEE_PAID) ? "Paid" : "Unpaid";
}

int findMemberIndexById(const Member members[], int memberId) {
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].registered && members[i].id == memberId) {
            return i;
        }
    }
    return -1;
}

int countFreeSlots(const int slotGrid[NUM_EQUIPMENT][NUM_SLOTS]) {
    int freeSlots = 0;
    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        for (int c = 0; c < NUM_SLOTS; c++) {
            if (slotGrid[r][c] == 0) {
                freeSlots++;
            }
        }
    }
    return freeSlots;
}

int calculatePresentDays(const int attendance[MAX_MEMBERS][DAYS_IN_WEEK], int memberIdx) {
    int totalPresent = 0;
    for (int d = 0; d < DAYS_IN_WEEK; d++) {
        if (attendance[memberIdx][d] == 1) {
            totalPresent++;
        }
    }
    return totalPresent;
}

void registerMember(Member members[]) {
    cout << "\n--- Register Member (Max " << MAX_MEMBERS << ") ---\n";

    int freeSlot = -1;
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (!members[i].registered) {
            freeSlot = i;
            break;
        }
    }

    if (freeSlot == -1) {
        cout << "All " << MAX_MEMBERS << " member slots are full.\n";
        return;
    }

    int memberId;
    while (true) {
        memberId = readIntInRange("Enter Member ID (1 - 9999): ", 1, 9999);
        if (findMemberIndexById(members, memberId) != -1) {
            cout << "Member ID " << memberId << " already exists. Enter another ID.\n";
        } else {
            break;
        }
    }

    string name = readNonEmptyLine("Enter Member Name: ");

    cout << "Select Plan:\n";
    cout << "  1. Monthly\n";
    cout << "  2. Quarterly\n";
    cout << "  3. Annual\n";
    int planChoice = readIntInRange("Choose plan (1-3): ", 1, 3);

    int feeChoice = readIntInRange("Fee paid? (1 = Paid, 0 = Unpaid): ", 0, 1);

    members[freeSlot].id = memberId;
    members[freeSlot].name = name;
    members[freeSlot].plan = static_cast<MembershipPlan>(planChoice);
    members[freeSlot].feeStatus = (feeChoice == 1) ? FEE_PAID : FEE_UNPAID;
    members[freeSlot].registered = true;

    cout << "Registered Member ID " << memberId << " (" << name << ") in Slot " << (freeSlot + 1) << ".\n";
}

void markAttendance(const Member members[], int attendance[MAX_MEMBERS][DAYS_IN_WEEK]) {
    cout << "\n--- Mark Weekly Attendance (1 = Present, 0 = Absent) ---\n";

    int memberId = readIntInRange("Enter Member ID: ", 1, 9999);
    int idx = findMemberIndexById(members, memberId);

    if (idx == -1) {
        cout << "No registered member found with ID " << memberId << ".\n";
        return;
    }

    cout << "Marking attendance for " << members[idx].name << " (ID: " << members[idx].id << "):\n";
    int day = 0;
    while (day < DAYS_IN_WEEK) {
        string prompt = "  " + DAY_NAMES[day] + " (1 = Present, 0 = Absent): ";
        attendance[idx][day] = readIntInRange(prompt, 0, 1);
        day++;
    }

    cout << "Attendance updated for " << members[idx].name << ".\n";
}

void viewAttendanceReport(const Member members[], const int attendance[MAX_MEMBERS][DAYS_IN_WEEK]) {
    cout << "\n--- Weekly Attendance & Percentage ---\n";

    bool hasMembers = false;
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].registered) {
            hasMembers = true;
            break;
        }
    }

    if (!hasMembers) {
        cout << "No registered members to display.\n";
        return;
    }

    cout << left << setw(7) << "ID"
         << setw(18) << "Name";
    for (int d = 0; d < DAYS_IN_WEEK; d++) {
        cout << setw(5) << DAY_NAMES[d];
    }
    cout << setw(10) << "Present"
         << setw(10) << "Percent" << "\n";
    cout << string(85, '-') << "\n";

    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].registered) {
            int presentDays = calculatePresentDays(attendance, i);
            double percentage = (static_cast<double>(presentDays) / DAYS_IN_WEEK) * 100.0;

            cout << left << setw(7) << members[i].id
                 << setw(18) << members[i].name;
            for (int d = 0; d < DAYS_IN_WEEK; d++) {
                cout << setw(5) << attendance[i][d];
            }
            string ratio = to_string(presentDays) + "/" + to_string(DAYS_IN_WEEK);
            cout << setw(10) << ratio
                 << fixed << setprecision(1) << percentage << "%\n";
        }
    }
}

void showSlotMatrix(const int slotGrid[NUM_EQUIPMENT][NUM_SLOTS]) {
    cout << "\nEquipment Time-Slot Matrix (0 = Free, Non-zero = Member ID):\n";
    cout << left << setw(15) << "Equipment";
    for (int c = 0; c < NUM_SLOTS; c++) {
        cout << setw(9) << SLOT_TIMES[c];
    }
    cout << "\n" << string(15 + NUM_SLOTS * 9, '-') << "\n";

    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        cout << left << setw(15) << EQUIPMENT_NAMES[r];
        for (int c = 0; c < NUM_SLOTS; c++) {
            cout << setw(9) << slotGrid[r][c];
        }
        cout << "\n";
    }
    cout << "Available slots: " << countFreeSlots(slotGrid)
         << " / " << (NUM_EQUIPMENT * NUM_SLOTS) << "\n";
}

void bookEquipmentSlot(const Member members[], int slotGrid[NUM_EQUIPMENT][NUM_SLOTS]) {
    cout << "\n--- Book Equipment Time Slot ---\n";
    showSlotMatrix(slotGrid);

    if (countFreeSlots(slotGrid) == 0) {
        cout << "No free slots available right now.\n";
        return;
    }

    int memberId = readIntInRange("\nEnter Registered Member ID: ", 1, 9999);
    int memberIdx = findMemberIndexById(members, memberId);
    if (memberIdx == -1) {
        cout << "Member ID " << memberId << " is not registered.\n";
        return;
    }

    cout << "\nSelect Equipment:\n";
    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        cout << "  " << (r + 1) << ". " << EQUIPMENT_NAMES[r] << "\n";
    }
    int eqChoice = readIntInRange("Choose equipment (1-3): ", 1, NUM_EQUIPMENT);

    cout << "\nSelect Time Slot:\n";
    for (int c = 0; c < NUM_SLOTS; c++) {
        string status = (slotGrid[eqChoice - 1][c] == 0)
            ? "[Free]"
            : "[Booked by ID " + to_string(slotGrid[eqChoice - 1][c]) + "]";
        cout << "  " << (c + 1) << ". " << SLOT_TIMES[c] << " " << status << "\n";
    }
    int slotChoice = readIntInRange("Choose time slot (1-4): ", 1, NUM_SLOTS);

    int rIdx = eqChoice - 1;
    int cIdx = slotChoice - 1;

    if (slotGrid[rIdx][cIdx] != 0) {
        cout << "Slot already booked by Member ID " << slotGrid[rIdx][cIdx] << ".\n";
        return;
    }

    slotGrid[rIdx][cIdx] = memberId;
    cout << "Booked " << EQUIPMENT_NAMES[rIdx] << " at " << SLOT_TIMES[cIdx]
         << " for " << members[memberIdx].name << " (ID: " << memberId << ").\n";
}

void searchMember(const Member members[], const int attendance[MAX_MEMBERS][DAYS_IN_WEEK]) {
    cout << "\n--- Search Member by ID ---\n";
    int memberId = readIntInRange("Enter Member ID: ", 1, 9999);
    int idx = findMemberIndexById(members, memberId);

    if (idx == -1) {
        cout << "Member with ID " << memberId << " not found.\n";
        return;
    }

    int presentDays = calculatePresentDays(attendance, idx);
    double percentage = (static_cast<double>(presentDays) / DAYS_IN_WEEK) * 100.0;

    cout << "\nMember Details:\n";
    cout << "  ID        : " << members[idx].id << "\n";
    cout << "  Name      : " << members[idx].name << "\n";
    cout << "  Plan      : " << planToString(members[idx].plan) << "\n";
    cout << "  Fee Status: " << feeStatusToString(members[idx].feeStatus) << "\n";
    cout << "  Attendance: " << presentDays << "/" << DAYS_IN_WEEK
         << " (" << fixed << setprecision(1) << percentage << "%)\n";
}

// Uses a pointer to update fee status directly in the target Member record
void updateMemberFeePointer(Member* targetMember, FeeStatus newStatus) {
    if (targetMember != nullptr) {
        targetMember->feeStatus = newStatus;
    }
}

void updateFeeStatus(Member members[]) {
    cout << "\n--- Update Member Fee Status ---\n";
    int memberId = readIntInRange("Enter Member ID: ", 1, 9999);
    int idx = findMemberIndexById(members, memberId);

    if (idx == -1) {
        cout << "Member with ID " << memberId << " not found.\n";
        return;
    }

    int statusChoice = readIntInRange("Set fee status (1 = Paid, 0 = Unpaid): ", 0, 1);
    FeeStatus updated = (statusChoice == 1) ? FEE_PAID : FEE_UNPAID;
    updateMemberFeePointer(&members[idx], updated);

    cout << "Updated fee status for " << members[idx].name
         << " (ID: " << members[idx].id << ") to " << feeStatusToString(members[idx].feeStatus) << ".\n";
}

void saveDataToFile(const Member members[], const int attendance[MAX_MEMBERS][DAYS_IN_WEEK],
                    const int slotGrid[NUM_EQUIPMENT][NUM_SLOTS]) {
    ofstream outFile(DATA_FILE.c_str());
    if (!outFile.is_open()) {
        cout << "Error: Could not open " << DATA_FILE << " for writing.\n";
        return;
    }

    for (int i = 0; i < MAX_MEMBERS; i++) {
        outFile << members[i].registered << " "
                << members[i].id << " "
                << static_cast<int>(members[i].plan) << " "
                << static_cast<int>(members[i].feeStatus) << " "
                << members[i].name << "\n";
    }

    for (int i = 0; i < MAX_MEMBERS; i++) {
        for (int d = 0; d < DAYS_IN_WEEK; d++) {
            outFile << attendance[i][d] << (d + 1 < DAYS_IN_WEEK ? " " : "");
        }
        outFile << "\n";
    }

    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        for (int c = 0; c < NUM_SLOTS; c++) {
            outFile << slotGrid[r][c] << (c + 1 < NUM_SLOTS ? " " : "");
        }
        outFile << "\n";
    }

    outFile.close();
    cout << "Data saved to " << DATA_FILE << ".\n";
}

void loadDataFromFile(Member members[], int attendance[MAX_MEMBERS][DAYS_IN_WEEK],
                      int slotGrid[NUM_EQUIPMENT][NUM_SLOTS]) {
    ifstream inFile(DATA_FILE.c_str());
    if (!inFile.is_open()) {
        cout << "No saved file (" << DATA_FILE << ") found yet.\n";
        return;
    }

    int regFlag = 0, idVal = 0, planVal = 1, feeVal = 0;
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (!(inFile >> regFlag >> idVal >> planVal >> feeVal)) {
            cout << "Warning: File format incomplete while reading members.\n";
            inFile.close();
            return;
        }
        inFile.ignore(numeric_limits<streamsize>::max(), ' ');
        string nameVal;
        getline(inFile, nameVal);

        members[i].registered = (regFlag == 1);
        members[i].id = idVal;
        members[i].plan = static_cast<MembershipPlan>(planVal);
        members[i].feeStatus = (feeVal == 1) ? FEE_PAID : FEE_UNPAID;
        members[i].name = nameVal;
    }

    for (int i = 0; i < MAX_MEMBERS; i++) {
        for (int d = 0; d < DAYS_IN_WEEK; d++) {
            if (!(inFile >> attendance[i][d])) {
                cout << "Warning: File format incomplete while reading attendance.\n";
                inFile.close();
                return;
            }
        }
    }

    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        for (int c = 0; c < NUM_SLOTS; c++) {
            if (!(inFile >> slotGrid[r][c])) {
                cout << "Warning: File format incomplete while reading slots.\n";
                inFile.close();
                return;
            }
        }
    }

    inFile.close();
    cout << "Data loaded from " << DATA_FILE << ".\n";
}

void handleFileMenu(Member members[], int attendance[MAX_MEMBERS][DAYS_IN_WEEK],
                    int slotGrid[NUM_EQUIPMENT][NUM_SLOTS]) {
    cout << "\n--- Text File Storage (" << DATA_FILE << ") ---\n";
    cout << "1. Save current data to file\n";
    cout << "2. Load data from file\n";
    int choice = readIntInRange("Choose option (1-2): ", 1, 2);

    if (choice == 1) {
        saveDataToFile(members, attendance, slotGrid);
    } else {
        loadDataFromFile(members, attendance, slotGrid);
    }
}

void printMenu() {
    cout << "\n==========================================\n";
    cout << "        GYM MANAGEMENT SYSTEM             \n";
    cout << "==========================================\n";
    cout << "1. Register Member\n";
    cout << "2. Mark Weekly Attendance (2D Array)\n";
    cout << "3. View Attendance & Percentage\n";
    cout << "4. Book Equipment Time Slot (2D Matrix)\n";
    cout << "5. Search Member by ID\n";
    cout << "6. Update Member Fee Status\n";
    cout << "7. Save / Load Data (Text File)\n";
    cout << "8. Exit\n";
    cout << "==========================================\n";
}

int main() {
    Member members[MAX_MEMBERS];
    int attendance[MAX_MEMBERS][DAYS_IN_WEEK] = {0};
    int slotGrid[NUM_EQUIPMENT][NUM_SLOTS] = {0};

    for (int i = 0; i < MAX_MEMBERS; i++) {
        members[i].id = 0;
        members[i].name = "";
        members[i].plan = PLAN_MONTHLY;
        members[i].feeStatus = FEE_UNPAID;
        members[i].registered = false;
    }

    bool keepRunning = true;
    do {
        printMenu();
        int rawChoice = readIntInRange("Enter your choice (1-8): ", 1, 8);
        MenuOption option = static_cast<MenuOption>(rawChoice);

        switch (option) {
            case OPT_REGISTER:
                registerMember(members);
                break;
            case OPT_MARK_ATTENDANCE:
                markAttendance(members, attendance);
                break;
            case OPT_VIEW_ATTENDANCE:
                viewAttendanceReport(members, attendance);
                break;
            case OPT_BOOK_SLOT:
                bookEquipmentSlot(members, slotGrid);
                break;
            case OPT_SEARCH_MEMBER:
                searchMember(members, attendance);
                break;
            case OPT_UPDATE_FEE:
                updateFeeStatus(members);
                break;
            case OPT_SAVE_LOAD:
                handleFileMenu(members, attendance, slotGrid);
                break;
            case OPT_EXIT:
                cout << "Exiting Gym Management System.\n";
                keepRunning = false;
                break;
        }
    } while (keepRunning);

    return 0;
}
