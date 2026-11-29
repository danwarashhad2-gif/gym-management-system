#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

const int MAX_MEMBERS = 3;
const int DAYS_IN_WEEK = 7;
const int NUM_EQUIPMENT = 3;
const int NUM_SLOTS = 4;

struct Member {
    int id;
    string name;
    string plan;
    bool feePaid;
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

// Clears invalid stream state and discards leftover input on the current line
void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads an integer within [minVal, maxVal] safely
int getValidatedInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (cin.peek() == '\n' || cin.peek() == ' ' || cin.peek() == '\r') {
                if (value >= minVal && value <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return value;
                }
            }
        }
        cout << "Invalid input! Please enter a whole number between "
             << minVal << " and " << maxVal << ".\n";
        clearInputStream();
    }
}

// Reads a non-empty line of text
string getValidatedNonEmptyLine(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        // Trim leading/trailing spaces to check if anything meaningful was entered
        size_t first = input.find_first_not_of(" \t\r\n");
        if (first != string::npos) {
            size_t last = input.find_last_not_of(" \t\r\n");
            return input.substr(first, last - first + 1);
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

// Finds member index by ID, or returns -1 if not found among registered members
int findMemberIndexById(const Member members[], int memberId) {
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].registered && members[i].id == memberId) {
            return i;
        }
    }
    return -1;
}

// Counts free slots available across the entire 2D equipment matrix
int countAvailableSlots(const int slotBookings[NUM_EQUIPMENT][NUM_SLOTS]) {
    int freeCount = 0;
    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        for (int c = 0; c < NUM_SLOTS; c++) {
            if (slotBookings[r][c] == 0) {
                freeCount++;
            }
        }
    }
    return freeCount;
}

// 1. Register Member (up to MAX_MEMBERS = 3 slots)
void registerMember(Member members[]) {
    cout << "\n--- Register Gym Member (Max " << MAX_MEMBERS << ") ---\n";

    int slotIndex = -1;
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (!members[i].registered) {
            slotIndex = i;
            break;
        }
    }

    if (slotIndex == -1) {
        cout << "Member capacity full! All " << MAX_MEMBERS << " member slots are already registered.\n";
        return;
    }

    int newId;
    while (true) {
        newId = getValidatedInt("Enter Member ID (1 - 9999): ", 1, 9999);
        if (findMemberIndexById(members, newId) != -1) {
            cout << "Member ID " << newId << " is already in use. Enter a different ID.\n";
        } else {
            break;
        }
    }

    string name = getValidatedNonEmptyLine("Enter Member Name: ");

    cout << "Select Membership Plan:\n";
    cout << "  1. Monthly\n";
    cout << "  2. Quarterly\n";
    cout << "  3. Annual\n";
    int planChoice = getValidatedInt("Choose plan (1-3): ", 1, 3);
    string plan = (planChoice == 1) ? "Monthly" : (planChoice == 2) ? "Quarterly" : "Annual";

    int feeChoice = getValidatedInt("Has the membership fee been paid? (1 = Yes, 0 = No): ", 0, 1);

    members[slotIndex].id = newId;
    members[slotIndex].name = name;
    members[slotIndex].plan = plan;
    members[slotIndex].feePaid = (feeChoice == 1);
    members[slotIndex].registered = true;

    cout << "Member registered successfully in Slot " << (slotIndex + 1)
         << " (ID: " << members[slotIndex].id << ", Name: " << members[slotIndex].name << ").\n";
}

// 2. Mark Attendance (2D Grid: members x 7 days)
void markAttendance(const Member members[], int attendance[MAX_MEMBERS][DAYS_IN_WEEK]) {
    cout << "\n--- Mark Weekly Attendance (1 = Present, 0 = Absent) ---\n";

    int memberId = getValidatedInt("Enter Member ID to mark attendance: ", 1, 9999);
    int idx = findMemberIndexById(members, memberId);

    if (idx == -1) {
        cout << "No registered member found with ID " << memberId << ".\n";
        return;
    }

    cout << "Marking attendance for: " << members[idx].name << " (ID: " << members[idx].id << ")\n";
    for (int d = 0; d < DAYS_IN_WEEK; d++) {
        string prompt = "  " + DAY_NAMES[d] + " (1 = Present, 0 = Absent): ";
        attendance[idx][d] = getValidatedInt(prompt, 0, 1);
    }

    cout << "Weekly attendance recorded for " << members[idx].name << ".\n";
}

// Recursive helper: sums present days for a member from dayIndex up to DAYS_IN_WEEK - 1
int recursiveAttendanceSum(const int attendance[MAX_MEMBERS][DAYS_IN_WEEK], int memberIdx, int dayIndex) {
    if (memberIdx < 0 || memberIdx >= MAX_MEMBERS) {
        return 0;
    }
    if (dayIndex >= DAYS_IN_WEEK) {
        return 0;
    }
    int todayPresent = (attendance[memberIdx][dayIndex] == 1) ? 1 : 0;
    return todayPresent + recursiveAttendanceSum(attendance, memberIdx, dayIndex + 1);
}

// 3. View Attendance & Percentage
void viewAttendanceAndPercentage(const Member members[], const int attendance[MAX_MEMBERS][DAYS_IN_WEEK]) {
    cout << "\n--- Attendance Grid & Percentage ---\n";

    bool anyRegistered = false;
    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].registered) {
            anyRegistered = true;
            break;
        }
    }

    if (!anyRegistered) {
        cout << "No members registered yet.\n";
        return;
    }

    cout << left << setw(8) << "ID"
         << setw(18) << "Name";
    for (int d = 0; d < DAYS_IN_WEEK; d++) {
        cout << setw(5) << DAY_NAMES[d];
    }
    cout << setw(10) << "Present"
         << setw(12) << "Attendance" << "\n";
    cout << string(88, '-') << "\n";

    for (int i = 0; i < MAX_MEMBERS; i++) {
        if (members[i].registered) {
            int presentDays = recursiveAttendanceSum(attendance, i, 0);
            double percentage = (static_cast<double>(presentDays) / DAYS_IN_WEEK) * 100.0;

            cout << left << setw(8) << members[i].id
                 << setw(18) << members[i].name;
            for (int d = 0; d < DAYS_IN_WEEK; d++) {
                cout << setw(5) << attendance[i][d];
            }
            cout << setw(10) << (to_string(presentDays) + "/" + to_string(DAYS_IN_WEEK))
                 << fixed << setprecision(1) << percentage << "%\n";
        }
    }
}

// Displays the 2D Equipment x Time Slot matrix (0 = Available, otherwise Member ID)
void displayEquipmentMatrix(const int slotBookings[NUM_EQUIPMENT][NUM_SLOTS]) {
    cout << "\nCurrent Equipment Slot Matrix (0 = Free, ID = Booked Member ID):\n";
    cout << left << setw(16) << "Equipment";
    for (int c = 0; c < NUM_SLOTS; c++) {
        cout << setw(10) << SLOT_TIMES[c];
    }
    cout << "\n" << string(16 + NUM_SLOTS * 10, '-') << "\n";

    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        cout << left << setw(16) << EQUIPMENT_NAMES[r];
        for (int c = 0; c < NUM_SLOTS; c++) {
            cout << setw(10) << slotBookings[r][c];
        }
        cout << "\n";
    }
    cout << "Total free slots available: " << countAvailableSlots(slotBookings)
         << " / " << (NUM_EQUIPMENT * NUM_SLOTS) << "\n";
}

// 4. Book Equipment Time Slot (2D Matrix: Equipment x Time Slots)
void bookEquipmentSlot(const Member members[], int slotBookings[NUM_EQUIPMENT][NUM_SLOTS]) {
    cout << "\n--- Book Equipment Time Slot ---\n";
    displayEquipmentMatrix(slotBookings);

    if (countAvailableSlots(slotBookings) == 0) {
        cout << "All equipment time slots are currently booked!\n";
        return;
    }

    int memberId = getValidatedInt("\nEnter Registered Member ID: ", 1, 9999);
    int memberIdx = findMemberIndexById(members, memberId);
    if (memberIdx == -1) {
        cout << "Booking failed: Member ID " << memberId << " is not registered.\n";
        return;
    }

    cout << "\nSelect Equipment:\n";
    for (int r = 0; r < NUM_EQUIPMENT; r++) {
        cout << "  " << (r + 1) << ". " << EQUIPMENT_NAMES[r] << "\n";
    }
    int eqChoice = getValidatedInt("Choose equipment (1-3): ", 1, NUM_EQUIPMENT);
    int eqIdx = eqChoice - 1;

    cout << "\nSelect Time Slot:\n";
    for (int c = 0; c < NUM_SLOTS; c++) {
        string status = (slotBookings[eqIdx][c] == 0)
            ? "[Available]"
            : "[Booked by ID " + to_string(slotBookings[eqIdx][c]) + "]";
        cout << "  " << (c + 1) << ". " << SLOT_TIMES[c] << " " << status << "\n";
    }
    int slotChoice = getValidatedInt("Choose time slot (1-4): ", 1, NUM_SLOTS);
    int slotIdx = slotChoice - 1;

    if (slotBookings[eqIdx][slotIdx] != 0) {
        cout << "Slot already booked by Member ID " << slotBookings[eqIdx][slotIdx]
             << ". Please choose another slot.\n";
        return;
    }

    slotBookings[eqIdx][slotIdx] = memberId;
    cout << "Confirmed! " << EQUIPMENT_NAMES[eqIdx] << " at " << SLOT_TIMES[slotIdx]
         << " booked for " << members[memberIdx].name << " (ID: " << memberId << ").\n";
}

// 5. Search Member by ID
void searchMemberById(const Member members[], const int attendance[MAX_MEMBERS][DAYS_IN_WEEK]) {
    cout << "\n--- Search Member by ID ---\n";
    int memberId = getValidatedInt("Enter Member ID to search: ", 1, 9999);
    int idx = findMemberIndexById(members, memberId);

    if (idx == -1) {
        cout << "Member with ID " << memberId << " was not found.\n";
        return;
    }

    int presentDays = recursiveAttendanceSum(attendance, idx, 0);
    double percentage = (static_cast<double>(presentDays) / DAYS_IN_WEEK) * 100.0;

    cout << "\nMember Found:\n";
    cout << "  ID        : " << members[idx].id << "\n";
    cout << "  Name      : " << members[idx].name << "\n";
    cout << "  Plan      : " << members[idx].plan << "\n";
    cout << "  Fee Status: " << (members[idx].feePaid ? "Paid" : "Unpaid") << "\n";
    cout << "  Attendance: " << presentDays << "/" << DAYS_IN_WEEK
         << " (" << fixed << setprecision(1) << percentage << "%)\n";
}

void displayMainMenu() {
    cout << "\n========================================\n";
    cout << "        GYM MANAGEMENT SYSTEM           \n";
    cout << "========================================\n";
    cout << "1. Register Member\n";
    cout << "2. Mark Attendance (2D Grid)\n";
    cout << "3. View Attendance & Percentage\n";
    cout << "4. Book Equipment Time Slot (2D Matrix)\n";
    cout << "5. Search Member by ID\n";
    cout << "6. Exit\n";
    cout << "========================================\n";
}

int main() {
    Member members[MAX_MEMBERS];
    int attendance[MAX_MEMBERS][DAYS_IN_WEEK] = {0};
    int slotBookings[NUM_EQUIPMENT][NUM_SLOTS] = {0};

    for (int i = 0; i < MAX_MEMBERS; i++) {
        members[i].id = 0;
        members[i].name = "";
        members[i].plan = "";
        members[i].feePaid = false;
        members[i].registered = false;
    }

    bool running = true;
    while (running) {
        displayMainMenu();
        int choice = getValidatedInt("Enter your choice (1-6): ", 1, 6);

        switch (choice) {
            case 1:
                registerMember(members);
                break;
            case 2:
                markAttendance(members, attendance);
                break;
            case 3:
                viewAttendanceAndPercentage(members, attendance);
                break;
            case 4:
                bookEquipmentSlot(members, slotBookings);
                break;
            case 5:
                searchMemberById(members, attendance);
                break;
            case 6:
                cout << "Exiting Gym Management System. Goodbye!\n";
                running = false;
                break;
        }
    }

    return 0;
}
