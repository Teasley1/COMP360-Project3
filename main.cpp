
/*
 * Name: Aniya Teasley
 * Course: COMP 360
 * Project: Project 3 - Auditorium Reservation System
 * Description: Uses object-oriented programming and
 * exception handling to manage auditorium reservations.
 */

#include <iostream>
#include <string>
#include <exception>
#include <limits>

using namespace std;

// Custom exception for a full auditorium
class NoSeatAvailable : public exception {
public:
    const char* what() const noexcept override {
        return "No Seat Available";
    }
};

// Auditorium reservation class
class Auditorium {
private:
    static const int ROWS = 3;
    static const int COLS = 5;

    string meetingDate;
    string meetingTime;
    int numberOfSeats;
    bool seats[ROWS][COLS];

public:
    // Constructor
    Auditorium(string date, string time)
        : meetingDate(date), meetingTime(time),
          numberOfSeats(ROWS * COLS) {

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                seats[r][c] = false;
            }
        }
    }

    // Check if all seats are reserved
    bool auditoriumFull() const {
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (!seats[r][c]) {
                    return false;
                }
            }
        }
        return true;
    }

    // Display meeting information
    void displayMeeting() const {
        cout << "Meeting Date: " << meetingDate << endl;
        cout << "Meeting Time: " << meetingTime << endl;
    }

    // Reserve a seat
    void StudentReserveSeat(int row, int col) {
        if (auditoriumFull()) {
            throw NoSeatAvailable();
        }

        if (row < 1 || row > ROWS ||
            col < 1 || col > COLS) {
            cout << "Invalid seat number." << endl;
            return;
        }

        if (seats[row - 1][col - 1]) {
            cout << "This seat is already reserved." << endl;
            return;
        }

        seats[row - 1][col - 1] = true;

        cout << "\nReservation successful!" << endl;
        displayMeeting();
        cout << "Seat: Row " << row
             << ", Column " << col << endl;
    }

    // Cancel a reservation
    void cancelReservation(int row, int col) {
        if (row < 1 || row > ROWS ||
            col < 1 || col > COLS) {
            cout << "Invalid seat number." << endl;
            return;
        }

        if (!seats[row - 1][col - 1]) {
            cout << "This seat is not reserved." << endl;
            return;
        }

        seats[row - 1][col - 1] = false;

        cout << "\nReservation canceled successfully."
             << endl;
        cout << "Row " << row << ", Column " << col
             << " is now available." << endl;
    }

    // Display the auditorium seating chart
    void displaySeats() const {
        int available = 0;

        cout << "\nAuditorium Seating Chart" << endl;
        cout << "A = Available, R = Reserved\n" << endl;
        cout << "        1   2   3   4   5" << endl;

        for (int r = 0; r < ROWS; r++) {
            cout << "Row " << r + 1 << "  ";

            for (int c = 0; c < COLS; c++) {
                if (seats[r][c]) {
                    cout << "[R] ";
                } else {
                    cout << "[A] ";
                    available++;
                }
            }
            cout << endl;
        }

        cout << "\nTotal seats: " << numberOfSeats << endl;
        cout << "Available seats: " << available << endl;
        cout << "Reserved seats: "
             << numberOfSeats - available << endl;
    }
};

// Main program
int main() {
    Auditorium auditorium("December 1, 2026", "10:00 AM");

    int choice;
    int row;
    int col;

    cout << "TEST University Auditorium" << endl;
    auditorium.displayMeeting();

    while (true) {
        cout << "\n--- Reservation Menu ---" << endl;
        cout << "1. Reserve a seat" << endl;
        cout << "2. Cancel a reservation" << endl;
        cout << "3. Display seating chart" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            if (cin.eof()) {
    return 0;
}
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                try {
                    if (auditorium.auditoriumFull()) {
                        throw NoSeatAvailable();
                    }

                    cout << "Enter row (1-3): ";
                    if (!(cin >> row)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid row input." << endl;
                        break;
                    }

                    cout << "Enter column (1-5): ";
                    if (!(cin >> col)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid column input." << endl;
                        break;
                    }

                    auditorium.StudentReserveSeat(row, col);
                }
                catch (const NoSeatAvailable& e) {
                    cout << "\n" << e.what() << endl;
                    auditorium.displayMeeting();
                }
                break;

            case 2:
                cout << "Enter row (1-3): ";
                if (!(cin >> row)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid row input." << endl;
                    break;
                }

                cout << "Enter column (1-5): ";
                if (!(cin >> col)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid column input." << endl;
                    break;
                }

                auditorium.cancelReservation(row, col);
                break;

            case 3:
                auditorium.displaySeats();
                break;

            case 4:
                cout << "Thank you. Goodbye!" << endl;
                return 0;

            default:
                cout << "Invalid choice. Try again." << endl;
        }
    }
}
