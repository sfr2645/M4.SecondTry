// M4.SecondTry.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Date {
private:
    int day, month, year;

    // Utility function to check if the year is a leap year
    bool isLeapYear(int y) const {
        return (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
    }

    // Utility function to get the number of days in a month
    int getDaysInMonth(int m, int y) const {
        switch (m) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(y) ? 29 : 28;
        default:
            return 0;
        }
    }

public:
    // Constructor
    Date(int d = 1, int m = 1, int y = 2000) : day(d), month(m), year(y) {}

    // Function to set the date
    void setDate(int d, int m, int y) {
        if (m < 1 || m > 12 || d < 1 || d > getDaysInMonth(m, y)) {
            cout << "Invalid date!" << endl;
        }
        else {
            day = d;
            month = m;
            year = y;
        }
    }

    // Display the date using the stream insertion operator
    friend ostream& operator<<(ostream& out, const Date& d) {
        out << d.month << " " << d.day << ", " << d.year;
        return out;
    }

    // Input the date using the stream extraction operator
    friend istream& operator>>(istream& in, Date& d) {
        in >> d.month >> d.day >> d.year;
        return in;
    }

    // Prefix increment operator
    Date& operator++() {
        int daysInMonth = getDaysInMonth(month, year);
        if (day == daysInMonth) {
            day = 1;
            month++;
            if (month == 13) {
                month = 1;
                year++;
            }
        }
        else {
            day++;
        }
        return *this;
    }

    // Postfix increment operator
    Date operator++(int) {
        Date temp = *this;
        ++(*this);  // Use prefix increment
        return temp;
    }

    // Prefix decrement operator
    Date& operator--() {
        if (day == 1) {
            month--;
            if (month == 0) {
                month = 12;
                year--;
            }
            day = getDaysInMonth(month, year);
        }
        else {
            day--;
        }
        return *this;
    }

    // Postfix decrement operator
    Date operator--(int) {
        Date temp = *this;
        --(*this);  // Use prefix decrement
        return temp;
    }

    // Subtraction operator (-), returns estimated number of days between two dates
    int operator-(const Date& other) const {
        return (this->year - other.year) * 365
            + (this->month - other.month) * 30
            + (this->day - other.day);
    }
};

int main() {
    Date d1;                  // default: 1/1/2000
    Date d2(15, 2, 2024);     // 2/15/2024

    cout << "d1: " << d1 << endl;
    cout << "d2: " << d2 << endl;

    ++d1;
    cout << "After ++d1: " << d1 << endl;

    d2--;
    cout << "After d2--: " << d2 << endl;

    int diff = d2 - d1;
    cout << "Difference (rough days): " << diff << endl;

    return 0;
}