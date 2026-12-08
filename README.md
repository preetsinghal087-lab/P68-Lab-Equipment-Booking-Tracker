# P68 – Lab Equipment Booking & Utilisation Tracker

A console-based C++ Object-Oriented Programming (OOP) project for managing laboratory instrument bookings, preventing overlapping reservations, recording bookings in a file, and identifying the most heavily used instrument.

## 1. Project information

| Item | Details |
|---|---|
| Project ID | P68 |
| Project title | Lab Equipment Booking & Utilisation Tracker |
| Domain | College Administration |
| Language | C++ |
| Application type | Console application |
| Difficulty | Medium |
| Main concepts | Classes, objects, constructors, array of objects, static members, file handling, exception handling |

## 2. Problem statement

Build a booking tracker for laboratory instruments. A static member counts total booking hours across all instruments, and a static function reports the total booking hours. Each booking is appended to a log file. A report reads the log back and finds the busiest instrument. Double booking of the same hour is not permitted.

## 3. Project objectives

- Maintain a list of laboratory instruments.
- Allow a user to book an instrument for a date, start hour, and duration.
- Prevent two bookings from occupying the same hour for the same instrument on the same date.
- Track total booked hours using a static data member.
- Provide a static member function to report total booked hours.
- Append every successful booking to a text file.
- Read booking records from the file and identify the busiest instrument.
- Demonstrate core C++ OOP concepts.

## 4. Features

1. **Instrument list:** Five sample instruments are available: Digital Microscope, Oscilloscope, Centrifuge Machine, 3D Printer, and Spectrophotometer.
2. **Book an instrument:** Enter an instrument ID, date (`YYYY-MM-DD`), start hour (0–23), and duration.
3. **Double-booking prevention:** The program checks every requested hour before accepting a booking.
4. **Daily schedule:** View all 24 hourly slots for a selected instrument and date.
5. **Total utilisation:** Display total booked hours across all instruments.
6. **Busiest instrument report:** Read the booking log and calculate which instrument has accumulated the most booked hours.
7. **Booking history:** Display saved booking records.
8. **File persistence:** Successful bookings are appended to `data/booking_log.txt` and loaded when the program starts.
9. **Exception handling:** Invalid time ranges and overlapping bookings are rejected with clear messages.

## 5. OOP concepts used

| OOP concept | Where it is used |
|---|---|
| Class | `Instrument` represents a laboratory instrument. |
| Objects | Each laboratory instrument is an object of the `Instrument` class. |
| Constructors | The parameterised constructor initializes an instrument's ID and name. |
| Array of objects | `instruments[MAX_INSTRUMENTS]` stores the five instrument objects. |
| Static data member | `Instrument::totalBookedHours` stores the combined booked hours. |
| Static member function | `Instrument::getTotalBookedHours()` returns the shared total. |
| Encapsulation | Instrument details and booking slots are private; public methods control access. |
| File handling | `ifstream` reads records and `ofstream` appends new records. |
| Exception handling | `invalid_argument` and `runtime_error` report invalid or unavailable bookings. |
| Constant member functions | Getter, availability, schedule, and reporting methods that do not modify object state are marked `const`. |

## 6. Repository structure

```text
P68-Lab-Equipment-Booking-Tracker/
│
├── src/
│   └── main.cpp
│
├── data/
│   └── booking_log.txt
│
├── README.md
└── .gitignore
```

## 7. Requirements

- Windows, Linux, or macOS.
- A C++ compiler that supports C++17:
  - Windows: MinGW-w64 (g++) or Visual Studio C++.
  - Linux: g++.
  - macOS: Clang.
- A terminal or IDE such as VS Code, Code::Blocks, or Visual Studio.

No external libraries are required.

## 8. How to compile and run

### Windows (MinGW-w64)

1. Install a C++ compiler such as MinGW-w64 and make sure `g++` is available in your terminal.
2. Open Command Prompt or the VS Code terminal in the project folder.
3. Compile:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o P68Tracker.exe
```

4. Run:

```bash
./P68Tracker.exe
```

### Linux

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o P68Tracker
./P68Tracker
```

### macOS

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o P68Tracker
./P68Tracker
```

**Important:** Run the program from the project root folder. The application uses the relative path `data/booking_log.txt`.

## 9. How to use the application

When the program starts, it displays a menu:

```text
===============================================
  LAB EQUIPMENT BOOKING & UTILISATION TRACKER
===============================================
1. View available instruments
2. Book an instrument
3. View an instrument's daily schedule
4. View total booked hours
5. Find the busiest instrument
6. View all booking records
0. Exit
-----------------------------------------------
Enter your choice:
```

### Example booking

```text
Enter your choice: 2

Enter instrument ID: LAB101
Enter booking date (YYYY-MM-DD): 2026-12-08
Enter start hour (0-23): 10
Enter duration in hours: 2

Booking successful!
Instrument : Digital Microscope
Date       : 2026-12-08
Time       : 10:00 to 12:00
```

### Example overlapping booking

If `LAB101` is already booked from 10:00 to 12:00 on `2026-12-08`, trying to book it from 11:00 to 13:00 on the same date is rejected:

```text
Booking failed: Double booking is not allowed.
One or more selected hours are occupied.
```

The same time can be booked for a different instrument.

## 10. Booking log format

Each successful booking is appended as one pipe-separated line:

```text
LAB101|Digital Microscope|2026-12-08|10|2
```

The fields are:

1. Instrument ID
2. Instrument name
3. Booking date
4. Start hour (24-hour format)
5. Duration in hours

The program reads this file on startup to restore occupied slots and total booked hours. The busiest-instrument report also reads the log file.

## 11. Validation and rules

- Instrument ID must match one of the listed instruments.
- Date must use `YYYY-MM-DD` format.
- Start hour must be between 0 and 23.
- Duration must be at least one hour.
- A booking must finish by 24:00; bookings cannot cross midnight.
- A slot already booked for the same instrument and date cannot be booked again.
- Invalid or malformed log entries are skipped while loading.

## 12. Testing checklist

| Test | Expected result |
|---|---|
| View instrument list | Five instruments are displayed. |
| Make a valid booking | Booking is saved successfully. |
| Book an occupied hour for the same instrument/date | Booking is rejected. |
| Book the same hour for another instrument | Booking is accepted. |
| Enter an invalid instrument ID | Error message is displayed. |
| Enter an invalid hour or duration | Booking is rejected. |
| Restart the program | Previous bookings are restored from the log. |
| View total booked hours | Combined booked hours are displayed. |
| Find busiest instrument | Instrument with the highest logged hours is displayed. |

## 13. Limitations and possible future improvements

- The sample project uses a fixed list of five instruments.
- Date validation checks the format and basic month/day ranges; it is not a full calendar validator.
- This is a local, single-user console application, not a networked reservation system.
- Future versions could add administrator login, instrument management, user details, cancellation, and a graphical interface.

## 14. GitHub submission

Create a new **public** repository on GitHub named:

`P68-Lab-Equipment-Booking-Tracker`

Then open a terminal in this project folder and run:

```bash
git init
git add .
git commit -m "Initial commit: add project structure and README"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/P68-Lab-Equipment-Booking-Tracker.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username.

### Suggested development commits

If you are building the project step by step, use meaningful commits as you complete each part. For example:

```bash
git add README.md .gitignore
git commit -m "Add project documentation and gitignore"

git add src/main.cpp
git commit -m "Add instrument class and booking menu"

git add src/main.cpp
git commit -m "Implement booking validation and overlap prevention"

git add src/main.cpp data/booking_log.txt
git commit -m "Add booking file storage and utilisation reports"

git push
```

Do not create fake or backdated commits. Make commits as you actually develop and test the project.

## 15. Academic integrity and demonstration

Understand the `Instrument` class, static member, static function, booking validation, file input/output, and exception handling before your lab demonstration. Be ready to explain how the program prevents overlapping bookings and how it calculates the busiest instrument.

---

**Project:** P68 – Lab Equipment Booking & Utilisation Tracker  
**Language:** C++  
**Application:** Console-based  
**Purpose:** OOP Lab project submission
