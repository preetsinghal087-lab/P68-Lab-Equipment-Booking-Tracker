#include <array>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

const int MAX_INSTRUMENTS = 5;
const int HOURS_PER_DAY = 24;
const string LOG_FILE = "data/booking_log.txt";

struct Booking {
    string instrumentId;
    string instrumentName;
    string date;          // YYYY-MM-DD
    int startHour;
    int duration;
};

class Instrument {
private:
    string id;
    string name;
    map<string, array<bool, HOURS_PER_DAY>> bookedSlots;

    static int totalBookedHours;

public:
    Instrument() : id(""), name("") {}

    Instrument(const string& instrumentId, const string& instrumentName)
        : id(instrumentId), name(instrumentName) {}

    string getId() const { return id; }
    string getName() const { return name; }

    bool isAvailable(const string& date, int startHour, int duration) const {
        auto day = bookedSlots.find(date);

        for (int hour = startHour; hour < startHour + duration; ++hour) {
            if (day != bookedSlots.end() && day->second[hour]) {
                return false;
            }
        }
        return true;
    }

    void reserve(const string& date, int startHour, int duration) {
        if (startHour < 0 || startHour >= HOURS_PER_DAY ||
            duration < 1 || duration > HOURS_PER_DAY ||
            startHour + duration > HOURS_PER_DAY) {
            throw invalid_argument("Invalid time. Choose a valid start hour and duration that ends by 24:00.");
        }

        if (!isAvailable(date, startHour, duration)) {
            throw runtime_error("Booking rejected: this instrument is already booked during at least one selected hour.");
        }

        auto& slots = bookedSlots[date];
        for (int hour = startHour; hour < startHour + duration; ++hour) {
            slots[hour] = true;
        }
        totalBookedHours += duration;
    }

    void restoreBooking(const string& date, int startHour, int duration) {
        // Used only while loading the log file. Invalid or duplicate records are ignored.
        if (startHour < 0 || startHour >= HOURS_PER_DAY ||
            duration < 1 || duration > HOURS_PER_DAY ||
            startHour + duration > HOURS_PER_DAY ||
            !isAvailable(date, startHour, duration)) {
            return;
        }

        auto& slots = bookedSlots[date];
        for (int hour = startHour; hour < startHour + duration; ++hour) {
            slots[hour] = true;
        }
        totalBookedHours += duration;
    }

    void displaySchedule(const string& date) const {
        cout << "\nSchedule for " << name << " (" << id << ") on " << date << "\n";
        cout << "------------------------------------------------\n";
        auto day = bookedSlots.find(date);

        for (int hour = 0; hour < HOURS_PER_DAY; ++hour) {
            bool occupied = (day != bookedSlots.end() && day->second[hour]);
            cout << setw(2) << setfill('0') << hour << ":00 - "
                 << setw(2) << hour + 1 << ":00  "
                 << (occupied ? "BOOKED" : "Available") << '\n';
        }
        cout << setfill(' ');
    }

    static int getTotalBookedHours() {
        return totalBookedHours;
    }
};

int Instrument::totalBookedHours = 0;

bool isValidDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    for (size_t i = 0; i < date.size(); ++i) {
        if (i != 4 && i != 7 && !isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

int findInstrumentIndex(Instrument instruments[], int count, const string& id) {
    for (int i = 0; i < count; ++i) {
        if (instruments[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

void appendBookingToFile(const Booking& booking) {
    ofstream file(LOG_FILE, ios::app);
    if (!file) {
        throw runtime_error("Could not open the booking log for writing. Check the data folder and permissions.");
    }

    file << booking.instrumentId << '|'
         << booking.instrumentName << '|'
         << booking.date << '|'
         << booking.startHour << '|'
         << booking.duration << '\n';

    if (!file) {
        throw runtime_error("The booking could not be saved to the log file.");
    }
}

void loadBookings(Instrument instruments[], int count) {
    ifstream file(LOG_FILE);
    if (!file) {
        return; // The log is created when the first booking is made.
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, date, startText, durationText;

        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, date, '|') ||
            !getline(ss, startText, '|') ||
            !getline(ss, durationText, '|')) {
            continue;
        }

        try {
            int startHour = stoi(startText);
            int duration = stoi(durationText);
            int index = findInstrumentIndex(instruments, count, id);
            if (index != -1 && isValidDate(date)) {
                instruments[index].restoreBooking(date, startHour, duration);
            }
        } catch (...) {
            // Ignore malformed records so one damaged line does not stop the program.
        }
    }
}

void showInstruments(const Instrument instruments[], int count) {
    cout << "\nAVAILABLE LAB INSTRUMENTS\n";
    cout << "---------------------------------------------\n";
    cout << left << setw(12) << "ID" << "Instrument\n";
    cout << "---------------------------------------------\n";
    for (int i = 0; i < count; ++i) {
        cout << left << setw(12) << instruments[i].getId()
             << instruments[i].getName() << '\n';
    }
}

void makeBooking(Instrument instruments[], int count) {
    showInstruments(instruments, count);

    string id, date;
    int startHour, duration;

    cout << "\nEnter instrument ID: ";
    cin >> id;
    int index = findInstrumentIndex(instruments, count, id);

    if (index == -1) {
        cout << "Error: Instrument ID not found.\n";
        return;
    }

    cout << "Enter booking date (YYYY-MM-DD): ";
    cin >> date;
    if (!isValidDate(date)) {
        cout << "Error: Invalid date format. Example: 2026-12-08\n";
        return;
    }

    cout << "Enter start hour (0-23): ";
    if (!(cin >> startHour)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Please enter a numeric hour.\n";
        return;
    }

    cout << "Enter duration in hours: ";
    if (!(cin >> duration)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Please enter a numeric duration.\n";
        return;
    }

    try {
        // Validate and reserve first. If saving fails, roll back by reporting the failure;
        // normal use should keep the data folder writable.
        if (startHour < 0 || startHour >= HOURS_PER_DAY ||
            duration < 1 || duration > HOURS_PER_DAY ||
            startHour + duration > HOURS_PER_DAY) {
            throw invalid_argument("Invalid time range. Booking must fit within the same day.");
        }

        if (!instruments[index].isAvailable(date, startHour, duration)) {
            throw runtime_error("Double booking is not allowed. One or more selected hours are occupied.");
        }

        Booking booking{instruments[index].getId(), instruments[index].getName(),
                        date, startHour, duration};

        // Save first, then update in-memory state so a file error does not reserve a slot.
        appendBookingToFile(booking);
        instruments[index].reserve(date, startHour, duration);

        cout << "\nBooking successful!\n";
        cout << "Instrument : " << booking.instrumentName << '\n';
        cout << "Date       : " << booking.date << '\n';
        cout << "Time       : " << setw(2) << setfill('0') << startHour
             << ":00 to " << setw(2) << startHour + duration << ":00\n";
        cout << setfill(' ');
    } catch (const exception& e) {
        cout << "\nBooking failed: " << e.what() << '\n';
    }
}

void viewSchedule(Instrument instruments[], int count) {
    string id, date;
    showInstruments(instruments, count);
    cout << "\nEnter instrument ID: ";
    cin >> id;

    int index = findInstrumentIndex(instruments, count, id);
    if (index == -1) {
        cout << "Error: Instrument ID not found.\n";
        return;
    }

    cout << "Enter date (YYYY-MM-DD): ";
    cin >> date;
    if (!isValidDate(date)) {
        cout << "Error: Invalid date format.\n";
        return;
    }

    instruments[index].displaySchedule(date);
}

void showTotalHours() {
    cout << "\nTOTAL BOOKED HOURS ACROSS ALL INSTRUMENTS: "
         << Instrument::getTotalBookedHours() << " hour(s)\n";
}

void showBusiestInstrument(const Instrument instruments[], int count) {
    ifstream file(LOG_FILE);
    if (!file) {
        cout << "\nNo booking records found yet.\n";
        return;
    }

    map<string, int> hoursByInstrument;
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, date, startText, durationText;
        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, date, '|') ||
            !getline(ss, startText, '|') ||
            !getline(ss, durationText, '|')) {
            continue;
        }

        try {
            int duration = stoi(durationText);
            if (duration > 0) hoursByInstrument[id] += duration;
        } catch (...) {
            // Skip malformed records.
        }
    }

    if (hoursByInstrument.empty()) {
        cout << "\nNo valid booking records found.\n";
        return;
    }

    string busiestId;
    int busiestHours = -1;
    for (const auto& entry : hoursByInstrument) {
        if (entry.second > busiestHours) {
            busiestId = entry.first;
            busiestHours = entry.second;
        }
    }

    string busiestName = "Unknown instrument";
    for (int i = 0; i < count; ++i) {
        if (instruments[i].getId() == busiestId) {
            busiestName = instruments[i].getName();
            break;
        }
    }

    cout << "\nBUSIEST INSTRUMENT REPORT\n";
    cout << "---------------------------------------------\n";
    cout << "Instrument : " << busiestName << " (" << busiestId << ")\n";
    cout << "Booked for : " << busiestHours << " hour(s)\n";
}

void showAllBookings() {
    ifstream file(LOG_FILE);
    if (!file) {
        cout << "\nNo booking records found yet.\n";
        return;
    }

    cout << "\nBOOKING LOG\n";
    cout << "------------------------------------------------------------------\n";
    cout << left << setw(10) << "ID" << setw(28) << "Instrument"
         << setw(13) << "Date" << "Time\n";
    cout << "------------------------------------------------------------------\n";

    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, date, startText, durationText;
        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, date, '|') ||
            !getline(ss, startText, '|') ||
            !getline(ss, durationText, '|')) {
            continue;
        }

        try {
            int start = stoi(startText);
            int duration = stoi(durationText);
            cout << left << setw(10) << id << setw(28) << name
                 << setw(13) << date
                 << setw(2) << setfill('0') << start << ":00 - "
                 << setw(2) << start + duration << ":00"
                 << setfill(' ') << '\n';
            found = true;
        } catch (...) {
            // Skip malformed records.
        }
    }

    if (!found) cout << "No valid bookings to display.\n";
}

void displayMenu() {
    cout << "\n===============================================\n";
    cout << "  LAB EQUIPMENT BOOKING & UTILISATION TRACKER\n";
    cout << "===============================================\n";
    cout << "1. View available instruments\n";
    cout << "2. Book an instrument\n";
    cout << "3. View an instrument's daily schedule\n";
    cout << "4. View total booked hours\n";
    cout << "5. Find the busiest instrument\n";
    cout << "6. View all booking records\n";
    cout << "0. Exit\n";
    cout << "-----------------------------------------------\n";
    cout << "Enter your choice: ";
}

int main() {
    // Array of objects: all instruments are represented as Instrument objects.
    Instrument instruments[MAX_INSTRUMENTS] = {
        Instrument("LAB101", "Digital Microscope"),
        Instrument("LAB102", "Oscilloscope"),
        Instrument("LAB103", "Centrifuge Machine"),
        Instrument("LAB104", "3D Printer"),
        Instrument("LAB105", "Spectrophotometer")
    };

    loadBookings(instruments, MAX_INSTRUMENTS);

    int choice;
    do {
        displayMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a menu number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                showInstruments(instruments, MAX_INSTRUMENTS);
                break;
            case 2:
                makeBooking(instruments, MAX_INSTRUMENTS);
                break;
            case 3:
                viewSchedule(instruments, MAX_INSTRUMENTS);
                break;
            case 4:
                showTotalHours();
                break;
            case 5:
                showBusiestInstrument(instruments, MAX_INSTRUMENTS);
                break;
            case 6:
                showAllBookings();
                break;
            case 0:
                cout << "\nThank you for using the Lab Equipment Booking Tracker!\n";
                break;
            default:
                cout << "Invalid choice. Select an option from the menu.\n";
        }
    } while (choice != 0);

    return 0;
}
