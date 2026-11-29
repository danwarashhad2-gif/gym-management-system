# Gym Management System (C++)

A menu-driven C++ console application for managing gym member registration, weekly attendance tracking via a 2D array and recursion, equipment time-slot booking via a 2D matrix, and member lookup by ID—built without object-oriented programming (no classes or OOP constructs).

## Features
1. **Register Member:** Store member ID, name, plan, and fee status in dedicated member records (Slots 1 to 3).
2. **Mark Attendance (2D Grid):** Record daily attendance (`1` = Present, `0` = Absent) across 7 days for up to 3 members.
3. **View Attendance & Percentage:** Display the full 2D attendance grid, calculate total present days using recursion (`recursiveAttendanceSum`), and show attendance percentage.
4. **Book Equipment Time Slot (2D Matrix):** View current slot availability and book Treadmill, Bench Press, or Squat Rack across 4 time slots (`8AM`, `12PM`, `4PM`, `8PM`) for registered members.
5. **Search Member by ID:** Search registered members by ID and display their details.

## How to Compile and Run
```bash
g++ main.cpp -o project
./project
